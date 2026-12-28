"""Direct damped motion and attached effect regression using the original behavioral models."""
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
from tools.tests import test_game_damped_motion_snapshot as motion
from tools.tests import game_effect_transition_150db9e0_guest as effect
from tools.tests import game_effect_transition_150db9e0_native as native
from tools.tests import game_effect_transition_150db9e0_callers as caller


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
    text = (GAME/source).read_text()
    start = text.index(name+'(')
    body = text[text.rindex('\n', 0, start)+1:text.index('\n}', start)+2]
    return words, text, body


def motion_cases(tmp, words, body, rom):
    assert struct.unpack_from('>I', rom, 0x22E78C)[0] == motion.ENTRY
    window = list(struct.unpack_from('>16I', rom, 0x16A4E4))
    connected = dict(zip(range(motion.ENTRY, motion.ENTRY+168, 4), words))
    for phase, flag in itertools.product((0, 8), (0, 1, 127, 128, 255)):
        memory = motion.fixture(4, phase=phase)
        memory[motion.ACTOR+0x70] = 5
        motion.put(memory, motion.TABLE+20, motion.ENTRY)
        cpu = motion.SnapshotOracle(window, memory, phase, entry=0x1513D034, connected=connected)
        cpu.r[7] = flag
        cpu.code = motion.StopCode(cpu.code, cpu, 0x1513D070)
        try:
            cpu.run()
        except motion.WindowEnd:
            pass
        else:
            raise AssertionError('callback failed to reach the caller boundary')
        assert cpu.calls == [(motion.ENTRY, (motion.ACTOR,))]
        assert cpu.r[4] == motion.ACTOR and cpu.r[7] == ((flag ^ 128)-128) & 0xFFFFFFFF
        for addr, value in motion.reference(memory).items():
            if not motion.STACK-0x500 <= addr < motion.STACK+0x208:
                assert cpu.memory[addr] == value

    seen = set()
    for pattern, step, phase, alias in itertools.product(
            range(12), motion.TIMES, (0, 8), (None, *motion.HISTORY, *motion.VEL, *motion.POS, 0x13C, 0x140)):
        actor = motion.ACTOR if alias is None else motion.STEP-alias
        memory = motion.fixture(pattern, step, phase, actor)
        expected = motion.reference(memory, actor)
        machine = motion.SnapshotOracle(words, memory, phase, actor).run()
        assert machine.memory == expected and machine.r[2] == 1 and not machine.calls
        seen.update(machine.visits)
    assert set(range(motion.ENTRY, motion.ENTRY+168, 4)) <= seen
    copy = '    *(struct17 *)(actor + 0x40) = *position;'
    variants = dict(selected=body,
                    lateSnapshot=body.replace(copy, '').replace('    return 1;', copy+'\n    return 1;'),
                    narrowSnapshot=body.replace(copy, '    *(f32 *)(actor + 0x40) = position->unk0;'),
                    noZDamping=body.replace('velocity->unk8 *= damping;', ''),
                    dampedY=body.replace('velocity->unk4 +=', 'velocity->unk4 *= damping; velocity->unk4 +='),
                    oldY=body.replace('    f32 damping', '    f32 old = velocity->unk4;\n    f32 damping')
                             .replace('position->unk4 += velocity->unk4', 'position->unk4 += old'),
                    fixedStep=body.replace('D_800BE9A4', '1.0f'),
                    wrongReturn=body.replace('return 1;', 'return 0;'))
    bodies = '\n'.join(v.replace('func_1514A4EC', key) for key, v in variants.items())
    harness = tmp/'motion.c'
    harness.write_text(motion.native_harness('#include "structs.h"\n'+bodies))
    for opt in ('-O0', '-O2', '-O3'):
        exe = tmp/'motion'
        subprocess.run([*motion.native_command(opt), '-fno-strict-aliasing', harness, '-o', exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)


def effect_cases(tmp, words, text, body, rom):
    seen = set()
    for case in effect.cases():
        seen.update(effect.check(words, case).visits)
    assert set(range(effect.ENTRY, effect.ENTRY+640, 4)) <= seen
    window = struct.unpack_from('>13I', rom, 0x56C00)
    assert window[9] == 0x0D436E78
    for actor, command, channel, mutation, private, phase, opcode in itertools.product(
            (0, effect.ACTOR), (-128, -1, 0, 1, 2, 127), (0, 128, 255), (0, 1), (0, 1), (0, 8), (0x35, 0x26)):
        case = effect.Case(actor=actor, channel=channel, mutation=mutation, private=private, phase=phase)
        caller.Connected(window, words, case, command, opcode).complete()
    report = native.verify(tmp, text, body)
    assert report['source_installed'] and len(report['effective_controls']) == 8


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        tmp = Path(folder)
        elf = (GAME/'build/conker.us.elf').read_bytes()
        rom = (GAME/'conker.us.bin').read_bytes()
        for va, offset, size in [(0x1513D034, 0x16A4E4, 64), (caller.WINDOW, 0x56C00, 52),
                                 (motion.TABLE+20, 0x22E78C, 4), (effect.CONSTANTS[0], 0x2456C0, 36)]:
            start = elf_slot_offset(elf, va, size)
            assert elf[start:start+size] == rom[offset:offset+size]
        words, _, body = slot(tmp, elf, rom, '176A00', motion.ENTRY, 42, 2)
        motion_cases(tmp, words, body, rom)
        print('Motion passed 2304 guest cases, 10 callback cases and 96 per native profile', flush=True)
        words, text, body = slot(tmp, elf, rom, '108E90', effect.ENTRY, 160, 25)
        effect_cases(tmp, words, text, body, rom)
        print('Effect passed', len(effect.cases()), 'guest cases, 576 caller cases and 4096 per native profile')
