"""Compare the extended emitter with US code through modeled callbacks."""
import itertools
from pathlib import Path
import struct
import sys
import subprocess
import shlex
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_extended_weighted_emitter_guard_match as source
from tools.experiments.game_four_head_lookup_match import payload
from tools.tests.test_game_extended_weighted_emitter import GameExtendedWeightedEmitterTests


def check_owner(folder, candidate):
    game = ROOT / 'conker'
    obj = 'build/src/game/generated_113D60.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=game, text=True)
    recipe, = [shlex.split(line) for line in plan.splitlines() if f' -o {obj}.compact ' in line]
    raw = folder / 'owner.o'
    subprocess.run(recipe[:-2] + [str(raw.relative_to(game)), recipe[-1]], cwd=game, check=True)
    assert payload(raw, source.FUNCTION) == payload(candidate, source.FUNCTION)


def check_native():
    suite = GameExtendedWeightedEmitterTests
    suite.setUpClass()
    try:
        test = suite('test_payload_layout_complete_copy_and_tail_resets')
        test.test_payload_layout_complete_copy_and_tail_resets()
        fixture = suite.path / (test._testMethodName + '.c')
        body = fixture.read_text()
        assert body.count('payload->field08 -= 1.0f;') == 1
        exe = fixture.with_suffix('')
        for opt in ('-O0', '-O2', '-O3'):
            for bad in (False, True):
                fixture.write_text(body.replace('payload->field08 -= 1.0f;', 'payload->field08 -= 2.0f;')
                                   if bad else body)
                subprocess.run(['cc', '-m32', opt, '-std=c99', '-fno-strict-aliasing', '-msse2',
                                '-mfpmath=sse', '-mstackrealign', '-ffreestanding', '-nostdlib',
                                '-static', '-fno-pie', '-no-pie', '-fno-stack-protector', '-ffp-contract=off',
                                '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error',
                                '-include', ROOT / 'conker/include/cbfd_function_names.h', fixture,
                                '-o', exe], check=True)
                assert ' T emitWeightedEventChildren\n' in subprocess.check_output(['nm', exe], text=True)
                assert (subprocess.run([exe], timeout=10).returncode != 0) == bad
    finally:
        suite.doClassCleanups()


def run(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10022000, 0x1000)
    cpu.mem_write(source.ENTRY, code)
    read, write = cpu.reg_read, cpu.reg_write
    record, origin, head, stack, stop = 0x20000, 0x21000, 0x22000, 0x180000, 0x151FF000
    cpu.mem_write(0xA13B8, struct.pack('>4f', 4, 2, 3, 25))
    cpu.mem_write(0xBE9A4, struct.pack('>f', 1))
    cpu.mem_write(0xDCD90, struct.pack('>f', 1))
    cpu.mem_write(0xDCDC4, struct.pack('>I', head))
    cpu.mem_write(head, struct.pack('>IIfIIIfI', 11, 0, .5, head + 16, 22, 0, 1, 0))
    cpu.mem_write(origin, struct.pack('>3f', 1, 2, 3))

    def callback(machine, pc, size, name):
        a, b, c, e = (read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        if name == 'func_15144B34':
            calls.append((name, a))
            write(reg.UC_MIPS_REG_V0, origin)
        elif name == 'func_150ADA68':
            calls.append(name)
            write(reg.UC_MIPS_REG_F0, struct.unpack('>I', struct.pack('>f', fraction))[0])
        elif name == 'func_1514470C':
            calls.append((name, a))
            cpu.mem_write(b, struct.pack('>3f', 1 + distance, 2, 3))
        elif name == 'func_150ADA20':
            calls.append(name)
            write(reg.UC_MIPS_REG_V0, random_word)
        elif name == 'func_15149130':
            args = bytes(cpu.mem_read(read(reg.UC_MIPS_REG_SP) + 16, 20))
            calls.append((name, a, b, c, e, args))
            write(reg.UC_MIPS_REG_V0, 0x24000 if success else 0)
        elif name == 'memcpy':
            assert a == 0x24028 and c == 60
            data = bytes(cpu.mem_read(b, c))
            # The two reserved ranges have unspecified initial contents.
            calls.append((name, data[:28], data[48:54], data[56:]))
            cpu.mem_write(a, data)
            write(reg.UC_MIPS_REG_V0, a)
        else:
            raise AssertionError(name)

    for name, addr in source.SYMBOLS.items():
        if name.startswith('D_'):
            continue
        cpu.mem_write(addr, struct.pack('>II', 0x03E00008, 0))
        cpu.hook_add(UC_HOOK_CODE, callback, name, addr, addr)
    results = []
    for phase, fraction, distance, random_word, success in itertools.product(
            (0., 1., 1.25, 3.25), (0., .5, .75), (0., 5., 6.), (0, 12, 0xFFFFFFFF), (0, 1)):
        calls = []
        cpu.mem_write(stack - 256, b'\xA5' * 256)
        cpu.mem_write(record, bytes(range(40)) + struct.pack('>3f', 0, 0, phase))
        write(reg.UC_MIPS_REG_SP, stack)
        write(reg.UC_MIPS_REG_RA, stop)
        write(reg.UC_MIPS_REG_A0, record)
        cpu.emu_start(source.ENTRY, stop, count=3000)
        assert read(reg.UC_MIPS_REG_PC) == stop and read(reg.UC_MIPS_REG_SP) == stack
        attempts = int(phase) if phase > 1 else 0
        assert calls.count(('func_1514470C', 11 if fraction <= .5 else 22)) == attempts
        assert sum(c[0] == 'memcpy' for c in calls) == (attempts if success and distance < 5 else 0)
        results.append((calls, bytes(cpu.mem_read(record, 52))))
    return results


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=ROOT / 'conker/build') as folder:
        obj, words = source.compile_candidate(ROOT, Path(folder))
        assert len(source.guard_rows(ROOT, obj, words)) == 14
        check_owner(Path(folder), obj)
        check_native()
        rom = (ROOT / 'conker/conker.us.bin').read_bytes()
        retail = run(rom[source.ROM:source.ROM + 612])
        assert run(struct.pack('>153I', *words)) == retail
        print(len(retail), 'raw and retail emitter cases matched')
