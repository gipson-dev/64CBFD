"""Exercise the direct attachment ring callback, dispatcher and factory."""
from unittest.mock import patch
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_attachment_ring_update_1519d240_match_guest as guest
from tools.tests import game_attachment_ring_update_1519d240_match_caller as caller
from tools.tests import game_attachment_ring_update_1519d240_match_inventory as inventory
from tools.tests import game_attachment_ring_update_1519d240_match_native as native

def slot(tmp, elf, rom, unit, entry, count, bindings):
    source = 'src/game/generated_'+unit+'.c'
    target = 'build/'+source+'.o'
    name = f'func_{entry:08X}'
    plan = subprocess.check_output(['make', '-Bn', target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if ' -o '+target+'.compact ' in line]
    assert '--function-object '+name+'=' not in plan
    obj = tmp/(unit+'.o')
    subprocess.run(cmd[:-2]+[obj, source], cwd=GAME, check=True)
    raw, refs = payload(obj, name)
    assert len(raw) == count*4 and len(refs) == bindings
    assert (raw, refs) == payload(GAME/target, name)
    with (GAME/'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == name for row in csv.DictReader(stream))
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    words = list(bound_blob(raw, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, entry, len(raw))
    pos = entry-0x14FD2B50
    assert struct.pack(f'>{count}I', *words) == elf[at:at+len(raw)] == rom[pos:pos+len(raw)]
    return tuple(words)


def public(memory):
    return {a: v for a, v in memory.items() if not guest.STACK-256 <= a < guest.STACK+256}


def check_guest(tmp, words, dispatcher):
    seen = set()
    count = parents = 0
    for case in guest.corpus():
        initial = guest.fixture(case)
        expected, answer, _ = guest.reference(initial, case)
        cpu = guest.Machine(words, case, initial).run()
        assert public(cpu.memory) == public(expected) and cpu.r[2] == answer, case
        assert not cpu.calls
        seen.update(cpu.visits)
        count += 1
    assert set(range(guest.ENTRY, guest.ENTRY+532, 4))-seen == {0x1519D278}
    # Feed the original dispatcher model the current verified ELF window.
    (tmp/'inventory-v12').mkdir()
    (tmp/'inventory-v12/func_15147740.bin').write_bytes(dispatcher)
    with patch.object(caller, 'O', tmp):
        for case in caller.parent_cases():
            expected, calls = caller.parent_reference(caller.parent_fixture(case), case)
            cpu = caller.ParentMachine(words, case).run()
            assert public(cpu.memory) == public(expected) and cpu.calls == calls, case
            parents += 1
    print(count, 'guest cases and', parents, 'dispatcher cases', flush=True)


def check_native(tmp):
    source = GAME/'src/game/generated_1CA420.c'
    # Redirect the historical fixture inputs to the live translation units.
    with patch.object(native, 'B', GAME.parent), patch.object(native, 'SELECTED', source), \
            patch.object(inventory, 'SELECTED', source):
        head, body, factory, copy, parent, observers, meta = native.prepare()
    # Keep the original byte oracle and access the current vector members.
    observers = observers.replace('p->velocity[i]', 'p->velocity.v[i]')
    observers = observers.replace('->position[i]', '->position.v[i]')
    observers = observers.replace('p->reserved21[i]', '((u8 *)p)[0x21+i]')
    head += """
typedef char PointSize[sizeof(OwnerEffectPoint1519D030)==12 ? 1 : -1];
typedef char EntryLayout[sizeof(AttachmentParticle1519D240)==36 &&
    __builtin_offsetof(AttachmentParticle1519D240, position)==0 &&
    __builtin_offsetof(AttachmentParticle1519D240, velocity)==12 ? 1 : -1];
typedef char CoreLayout[sizeof(EffectCore15147A80)==160 &&
    __builtin_offsetof(EffectCore15147A80, position)==0x54 &&
    __builtin_offsetof(EffectCore15147A80, optional)==0x60 &&
    __builtin_offsetof(EffectCore15147A80, payload)==0x98 ? 1 : -1];
"""
    parts = (head, body, factory, copy, parent, observers, meta)
    print(meta, flush=True)
    with patch.object(native, 'O', tmp):
        for opt in ('-O0', '-O2', '-O3'):
            report, objects = native.build_run(parts, 'ring'+opt, opt)
            assert report['exit'] == 0, report
            if opt == '-O2':
                support = objects
        for label, old, new in [
                ('gate', 'count < 2', 'count < 1'),
                ('opacity', 'opacity = 255', 'opacity = 254'),
                ('drag', 'velocity.v[2] *= payload->field30', 'velocity.v[2] *= 1.0f'),
                ('copy', '= entries[front].position;', '= entries[front].velocity;'),
                ('clear', '+ 0x5C) = 0.0f', '+ 0x5C) = 1.0f')]:
            assert body.count(old) == 1
            changed = (head, body.replace(old, new), *parts[2:])
            report, _ = native.build_run(changed, label, '-O2', support)
            assert report['exit'] in (11, 12, 13, 14, 15), report
    print('Three native profiles and five controls passed')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        elf = (GAME/'build/conker.us.elf').read_bytes()
        rom = (GAME/'conker.us.bin').read_bytes()
        words = slot(tmp, elf, rom, '1CA420', guest.ENTRY, 133, 4)
        slot(tmp, elf, rom, '174BF0', 0x15147A80, 115, 7)
        ptr = elf_slot_offset(elf, 0x8008A20C, 4)
        assert elf[ptr:ptr+4] == rom[0x22ECCC:0x22ECD0] == struct.pack('>I', guest.ENTRY)
        pos = elf_slot_offset(elf, caller.PARENT, 400)
        dispatcher = elf[pos:pos+400]
        off = caller.PARENT-0x14FD2B50
        assert dispatcher == rom[off:off+400]
        check_native(tmp)
        check_guest(tmp, words, dispatcher)
