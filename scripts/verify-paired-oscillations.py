"""Verify paired oscillator options against the cartridge and SDK32 C."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_paired_oscillation_emitter_1515ab88_guest as guest
from tools.tests import game_paired_oscillation_emitter_1515ab88_native as native
from tools.check_record_display_list_renderer_151582c8_pool import _sections, verify as verify_pool

from tools.tests import game_paired_oscillation_emitter_1515ab88_connected as connected
from tools.experiments.game_actor_classifier_candidates import sections


UNIT = 'src/game/generated_185560.c'
EMITTER = 'src/game/paired_oscillations.c'
TARGET = 'build/' + UNIT + '.o'
ELF = (GAME / 'build/conker.us.elf').read_bytes()
ROM = (GAME / 'conker.us.bin').read_bytes()
SYMS = {name: r[1] for _, name, r, _ in symbol_rows(ELF) if name}


def linked(addr, size):
    at = elf_slot_offset(ELF, addr, size)
    off = addr - 0x15000000 + 0x2D4B0 if addr >= 0x15000000 else addr - 0x10000000
    assert ELF[at:at+size] == ROM[off:off+size]
    return ROM[off:off+size]


def sdk32(tmp):
    cases = list(guest.corpus()) + [guest.Case(accumulator=v, time=0.) for v in (0., 1., 2.)]
    blob = bytearray()
    fields = [(i, 4) for i in range(40, 92, 4)]
    for case in cases:
        initial = guest.fixture(case)
        wanted, _, packets, payloads, count = guest.reference(initial, case)
        guest.compare(case, [('retail', guest.truth())])
        blob += struct.pack('<4I', case.seed, case.failures, count, guest.bits(case.time))
        for state in (initial, wanted):
            blob += native.native(guest.data(state, guest.STATE, 128), fields)
        for i in range(7):
            blob += native.native(packets[i], native.FIELDS) if i < count else bytes(112)
        success = iter(payloads)
        for i in range(7):
            copied = i < count and not (case.failures >> i & 1)
            blob += native.native(next(success), native.PAYLOAD) if copied else bytes(40)
    assert len(blob) == 1336 * len(cases)
    fixture = tmp / 'rows.bin'
    fixture.write_bytes(blob)
    asm = tmp / 'rows.S'
    asm.write_text(f'.section .rodata\n.balign 4\n.global rows\nrows:\n.incbin "{fixture}"\n'
                   '.section .note.GNU-stack,"",@progbits\n')
    body = (GAME / EMITTER).read_text()
    runtime = native.RUNTIME.replace('void*memcpy(void*d,const void*s,u32 n)',
                                     'void*memcpy(void*d,const void*s,size_t n)') + native.START.replace(
        'void _start(void)', '__attribute__((force_align_arg_pointer)) void _start(void)')
    variants = [(body, opt) for opt in ('-O0', '-O2', '-O3')]
    for old, new in [('0x4000 | 0x8000', '0x8000'), ('? 0x40 : 0', '? 0x80 : 0'),
                     ('accumulator > 1.0f', 'accumulator >= 1.0f')]:
        assert old in body
        variants.append((body.replace(old, new), '-O2'))
    for variant, opt in variants:
        src, exe = tmp / 'emitter.c', tmp / 'emitter'
        src.write_text(variant + f'\n#define ROW_COUNT {len(cases)}\n' + runtime)
        subprocess.run(native.native_command(opt, True) + [
            '-fstrict-aliasing', '-fno-inline', '-Wno-unused-function', src, asm, '-o', exe],
            cwd=GAME.parent, check=True)
        result = subprocess.run([exe], capture_output=True, timeout=30)
        assert not result.stderr
        assert result.returncode == 0 if variant == body else result.returncode > 0
    print(len(cases)*3, 'SDK32 executions and three negative controls passed')


def verify(tmp):
    plan = subprocess.check_output(['make', '-Bn', TARGET], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if '/cc -c ' in line and ' -o ' + TARGET + '.compact ' in line)
    obj = tmp / 'owner.o'
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    command, = [shlex.split(step) for line in plan.splitlines() for step in line.split(' && ')
                if step.startswith('../ido/') and step.endswith(' ' + EMITTER)]
    base = 'D_800A6414'
    assert f'--literal-object {base}={command[-2]}' in plan
    emitter = tmp / 'emitter.o'
    subprocess.run(command[:-2] + [emitter, EMITTER], cwd=GAME, check=True)
    report = verify_pool(obj, emitter=emitter)
    assert report['emitter_verified'] and report['complete_owner_functions'] == 37
    name = 'func_1515AB88'
    raw, refs = payload(emitter, name)
    assert len(raw) == 1028 and len(refs) == 24
    pool = sections(emitter)['.rodata'][1]
    assert SYMS[base] == 0x800A6414
    pos = elf_slot_offset(ELF, SYMS[base], 12)
    assert ELF[pos:pos+12] == pool[:12] == ROM[0x2275E0+0x238F4:0x2275E0+0x23900]
    fitted, bindings = payload(GAME / TARGET, name)
    translated = {i: [(kind, base if sym == '.rodata' else sym) for kind, sym in rows]
                  for i, rows in refs.items()}
    assert fitted == raw and list(translated.items()) == list(bindings.items())
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(r['function'] == name for r in csv.DictReader(stream))
    from tools.check_record_display_list_renderer_151582c8_pool import _sections
    data = emitter.read_bytes()
    offsets = {label: hdr[4] for _, label, hdr in _sections(data)[0]}
    bad = tmp / 'mutated.o'
    for section, delta in [('.text', 372), ('.rodata', 0), ('.rodata', 4), ('.rodata', 8),
                           ('.rodata', 12), ('.rel.text', 3)]:
        at = offsets[section] + delta
        bad.write_bytes(data[:at] + bytes([data[at] ^ 1]) + data[at+1:])
        try:
            verify_pool(obj, emitter=bad)
        except ValueError:
            continue
        raise AssertionError((section, delta, 'corrupt emitter accepted'))
    for fn, size in [(name, 1028), ('func_150ADA20', 72), ('func_150ADA68', 100),
                     ('func_15130280', 244), ('memcpy', 44), ('func_15149264', 180)]:
        (tmp / f'original-{fn}.bin').write_bytes(linked(SYMS[fn], size))
    with patch.object(guest.r, 'O', tmp):
        assert tuple(bound_blob(fitted, bindings, SYMS)) == guest.truth()
        direct = tuple(bound_blob(raw, refs, {**SYMS, '.rodata': SYMS[base]}))
        assert direct == guest.truth()
        images = [('retail', guest.truth()), ('raw', direct)]
        for case in guest.corpus():
            guest.compare(case, images)
        assert struct.unpack_from('>I', ROM, 0x22F0A4)[0] == guest.ENTRY
        for seed, failures, phase, value in itertools.product(
                connected.SEEDS, (0, 255), (0, 8), (0.5, 2.5)):
            case = guest.Case(seed=seed, failures=failures, phase=phase, accumulator=value)
            for caller in (False, True):
                connected.run(case, images, caller)
        print('Guest and connected dispatcher comparisons passed', flush=True)
        sdk32(tmp)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as directory:
        verify(Path(directory))
