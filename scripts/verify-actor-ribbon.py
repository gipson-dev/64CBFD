"""Verify the six-segment actor ribbon's IDO schedule and US bindings."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_151D014C'
OWNER = 'build/src/game/generated_1FA770.c.o'


def verify(tmp, source=GAME / 'src/game/generated_1FA770.c', ledger=GAME / 'retail_word_patches.us.csv'):
    plan = subprocess.check_output(['make', '-Bn', OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f' -o {OWNER}.compact ' in line and '/cc -c ' in line]
    obj = tmp / 'ribbon.o'
    subprocess.run([*cmd[:-2], obj, source.relative_to(GAME)], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1956 and len(refs) == len(bindings) == 38
    with ledger.open() as stream:
        rows = [row for row in csv.DictReader(stream) if row['function'] == NAME]
    offsets = [i for i in range(0, 1956, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 338 and offsets == [int(row['offset'], 0) for row in rows]
    for row, i in zip(rows, offsets):
        assert row['omit'] == 'false' and not row['insert_after'] and not row['insert_after_relocations']
        for key, data, table in [('expected', raw, refs), ('replacement', fitted, bindings)]:
            assert int(row[key], 0) == struct.unpack_from('>I', data, i)[0]
            assert row[key + '_relocations'] == ('|'.join(':'.join(x) for x in table.get(i, [])) or '-')

    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}

    def linked(addr, size):
        start = elf_slot_offset(elf, addr, size)
        return elf[start:start+size]

    assert symbols[NAME] == 0x151D014C
    assert linked(0x8008A680, 4) == rom[0x22F140:0x22F144] == struct.pack('>I', symbols[NAME])
    assert linked(0x15149490, 80) == rom[0x176940:0x176990]
    target = linked(symbols[NAME], 1956)
    assert target == rom[0x1FD5FC:0x1FD5FC+1956]
    assert struct.pack('>489I', *bound_blob(fitted, bindings, symbols)) == target

    # The last seven floats are contiguous after removal of a duplicate 1/6.
    pool = sections(obj)['.rodata'][1]
    assert pool[116:] == linked(0x800AB050, 28) == rom[0x24FB10:0x24FB2C]
    pairs = [pos for pos, entries in refs.items() if entries[0][1] == '.rodata']
    assert len(pairs) == 14
    # The opposite-edge calculation delays the literal load until the cursor advances.
    assert 0x4E0 in pairs and 0x434 not in pairs
    for pos in (0x438, 0x43C, 0x440, 0x448, 0x450, 0x46C, 0x47C, 0x498):
        assert pos not in offsets
    for i in range(7):
        hi, lo = pairs[2*i:2*i+2]
        assert refs[hi] == [('R_MIPS_HI16', '.rodata')]
        assert refs[lo] == [('R_MIPS_LO16', '.rodata')]
        assert raw[hi+2:hi+4] == bytes(2) and raw[lo+2:lo+4] == struct.pack('>H', 116+4*i)

    # IDO branches to word 228 and retail to word 229. Only IDO's private spill runs
    # on both paths. Retail annuls the register transfer on fallthrough.
    words = struct.unpack('>489I', raw)
    truth = struct.unpack('>489I', target)
    assert words[224:226] == (0x45000003, 0xE7A800EC)
    assert truth[224:226] == (0x45020004, 0x44814000)
    assert words[0] == truth[0] == 0x27BDFEB8
    print('Verified actor ribbon, 489 words, 338 guards and seven literals')

    # Resolve the compact pool against the seven verified US addresses.
    fixed, relocated = bytearray(raw), dict(refs)
    for j in range(7):
        hi, lo = pairs[2*j:2*j+2]
        name = 'D_%08X' % (0x800AB050 + 4*j)
        assert symbols[name] == 0x800AB050 + 4*j
        fixed[lo+2:lo+4] = bytes(2)
        relocated[hi] = [('R_MIPS_HI16', name)]
        relocated[lo] = [('R_MIPS_LO16', name)]
    streams = [truth, bound_blob(bytes(fixed), relocated, symbols), bound_blob(fitted, bindings, symbols)]
    replay(tmp, streams, source)


def replay(tmp, streams, source):
    import json
    import os
    from unittest.mock import patch

    manifest = GAME.parent / 'tools/experiments/game_actor_ribbon_151d014c_match_manifest.json'
    baseline = tmp / json.loads(manifest.read_text())['build'] / 'baseline'
    baseline.mkdir(parents=True)
    (baseline / 'conker').symlink_to(GAME, target_is_directory=True)
    (tmp / 'conker/include').symlink_to(GAME / 'include', target_is_directory=True)
    with patch.dict(os.environ, CBFD_CONSUMER_ROOT=str(tmp), CBFD_ACTOR_RIBBON_151D014C_OUT=str(tmp)):
        from tools.tests import game_actor_ribbon_151d014c_match_guest as guest
        from tools.tests import game_actor_ribbon_151d014c_match_native as native

    rows = list(guest.cases())
    seen, parent = set(), set()
    rendered = attempts = 0
    for mode in (-1, 0, 1):
        for case in rows if mode <= 0 else rows[::8]:
            vm = guest.check(streams, case, mode)
            (seen if mode < 0 else parent).update(vm.visits)
            rendered += vm.r[2] == guest.D + 184
            attempts += 1
    assert set(range(489)) - {(p-guest.ENTRY)//4 for p in seen} == {35, 228}
    assert set(range(guest.PARENT, guest.PARENT+80, 4)) <= parent
    assert rendered == 256
    print(len(rows), attempts, rendered, flush=True)
    (tmp / 'selected-v29.c').write_bytes(source.read_bytes())
    native.main()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        verify(Path(folder))
