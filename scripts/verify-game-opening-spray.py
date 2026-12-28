"""Check opening spray scheduling, channel forwarding and packet contents."""
import csv
import importlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = 'src/game_EF410.c'


def band_order(trace, sp):
    # Raw IDO initializes the private flag immediately after the second
    # provider. Permit exactly this move across 18 disjoint accesses.
    items = list(trace)
    flag = ('W', sp + 88, 1)
    keys = [tuple(event[:3]) for event in items]
    assert keys.count(flag) == 1
    index = keys.index(flag)
    assert keys[index + 1] == ('R', sp + 104, 4)
    assert keys[index + 19] == ('W', sp + 89, 1)
    for kind, address, size in keys[index + 1:index + 19]:
        assert kind in ('R', 'W') and not address <= sp + 88 < address + size
    items.insert(index + 18, items.pop(index))
    return items


def checked_state(g, model, label):
    if label == 'raw':
        sp = g.STACK + model.case.phase - 240
        model.trace = band_order(model.trace, sp)
        model.events = band_order(model.events, sp)
    return g.state(model)


def check_packets(g, programs, size):
    visited = set()
    count = 0
    for case in g.cases():
        initial = g.fixture(case)
        states = []
        for label, words in programs.items():
            model = g.Oracle(words, initial, case)
            model.run()
            g.check(model, initial, case)
            assert model.r[31] == model.before[31]
            states.append(checked_state(g, model, label))
            if label == 'raw':
                visited.update(model.visits)
        assert all(state == states[0] for state in states)
        count += 1
    assert count == 1024 and set(range(g.ENTRY, g.ENTRY + size * 4, 4)) <= visited
    print(dict(cases_per_stream=count, streams=len(programs), visited_words=size))


def check_channel(g, programs, rom):
    # Stop before the next builder. The old fixture also assumes a stubbed helper.
    begin, end = 0x150295D4, 0x150295E0
    words = struct.unpack_from('>3I', rom, 0x56A84)
    assert words == (0x93A40773, 0x0C000000 | ((g.ENTRY >> 2) & 0x3FFFFFF), 0xAFA400E0)
    for case in [g.Case(), g.Case(255, 7, 8, 3, 1), g.Case(0x87654321, 91, 0, 1)]:
        sp = g.STACK + case.phase
        initial = g.fixture(case)
        g.put(initial, sp + 0x773, case.channel, 1)
        states = []
        for label, target in programs.items():
            code = dict(zip(range(g.ENTRY, g.ENTRY + 816, 4), target))
            code[end] = 0
            m = g.Oracle(words, initial, case, entry=begin, connected=code)
            m.code = g.WindowCode(m.code, m)
            m.code.ends = (end,)
            try:
                m.run()
            except g.WindowBoundary:
                pass
            else:
                raise AssertionError('caller escaped')
            g.check(m, initial, case)
            assert g.read(m.memory, sp + 0xE0) == case.channel & 255
            assert m.r[31] == end and m.r[29] == sp
            states.append(checked_state(g, m, label))
        assert all(row == states[0] for row in states)
    return {'channel_cases': 3}


def verify(tmp):
    obj = 'build/' + UNIT + '.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and obj + '.compact ' in line)
    subprocess.run(cmd[:-2] + [tmp / 'raw.o', UNIT], cwd=GAME, check=True)
    owner = (GAME / UNIT).read_text()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guarded = {int(row['offset'], 16) for row in csv.DictReader(stream)
                   if row['function'] == 'func_150C1F60'}
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}

    tag, size, sites = 'opening_spray_150c1f60', 204, 23
    work = tmp / tag
    baseline = work / 'baseline/conker/build'
    baseline.mkdir(parents=True)
    (baseline / 'conker.us.elf').write_bytes(elf)
    packet = importlib.import_module('tools.experiments.game_' + tag + '_match')
    name = packet.FUNCTION
    assert len(guarded) == 36 and min(guarded) == 0x22C
    code, refs = payload(tmp / 'raw.o', name)
    assert len(code) == size * 4 and len(refs) == sites
    fitted = payload(GAME / obj, name)

    entry = int(name[5:], 16)
    offset = elf_slot_offset(elf, entry, size * 4)
    fmt = '>%dI' % size
    programs = dict(retail=list(struct.unpack_from(fmt, rom, entry - 0x14FD2B50)),
                    raw=list(bound_blob(code, refs, symbols)),
                    fitted=list(bound_blob(*fitted, symbols)),
                    linked=list(struct.unpack_from(fmt, elf, offset)))
    assert programs['retail'] == programs['fitted'] == programs['linked']
    changed = {i for i in range(0, len(code), 4)
               if code[i:i+4] != fitted[0][i:i+4] or refs.get(i) != fitted[1].get(i)}
    assert changed == guarded
    assert refs == fitted[1] and guarded.isdisjoint(refs)
    assert refs[0x278] == [('R_MIPS_HI16', 'D_800A0250')]
    assert refs[0x280] == [('R_MIPS_HI16', 'D_800A0254')]
    with patch.object(packet, 'OUT', work), patch.dict(packet.MANIFEST, selected_source=owner):
        guest = importlib.import_module('tools.tests.game_' + tag + '_guest')
        native = importlib.import_module('tools.tests.game_' + tag + '_native')
        with patch.object(guest, 'streams', return_value=programs):
            check_packets(guest, programs, size)
            print(guest.faults())
            print(check_channel(guest, programs, rom))
            native.main()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
