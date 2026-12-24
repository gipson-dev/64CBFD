"""Compare the two DADB0 vector leaves with private IDO scheduling trials."""
import csv
from math import sqrt
from pathlib import Path
from random import Random
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_WRITE, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_owner_radial_height_match import elf_slot_offset

GAME = ROOT / 'conker'
DOT, LENGTH = 0x150AD900, 0x150AD930
DATA, END, STACK = 0x300000, 0x310000, 0x31F000
SOURCE = """typedef float f32;
extern f32 sqrtf(f32);
#pragma intrinsic (sqrtf)
f32 func_150AD900(f32 *a, f32 *b) {
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

f32 func_150AD930(f32 *a) {
    register f32 x = a[0], y = a[1], z = a[2];
    return sqrtf(x*x + y*y + z*z);
}
"""


def retail():
    rom = (GAME / 'conker.us.bin').read_bytes()
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    raw, _, refs = parse_object(GAME / 'build/asm/DADB0.s.o')
    i = elf_slot_offset(elf, DOT, 96)
    assert not refs and len(raw) == 96 and raw == elf[i:i+96] == rom[0xDADB0:0xDAE10]
    expected = {DOT: {0x1000AD58, 0x1000ADD0, 0x1000AED8}, LENGTH: {0x1000AD90, 0x1000AEE4}}
    with (ROOT / 'DOCS/WORKING_NOTES/3735-game-interior-calls.tsv').open() as table:
        for row in csv.DictReader(table, delimiter='\t'):
            entry = int(row['entry'][5:], 16)
            if entry in expected:
                expected[entry].update(int(v, 16) for v in row['game_jal_sites'].split(','))
    for entry, sites in expected.items():
        jal = struct.pack('>I', 0x0C000000 | ((entry >> 2) & 0x3FFFFFF))
        actual = set()
        for base, offset, size in [(0x10001000, 0x1000, 164048), (0x15000000, 0x2D4B0, 2072880),
                                   (0x16000000, 0x255880, 19800)]:
            pos = elf_slot_offset(elf, base, size)
            assert elf[pos:pos+size] == rom[offset:offset+size]
            actual.update(base+j for j in range(0, size, 4) if rom[offset+j:offset+j+4] == jal)
        assert actual == sites and len(actual) == (10 if entry == DOT else 8)
    return raw


def compile_pair(directory, flags, source):
    # Relative paths keep IDO outputs inside the private directory on WSL.
    path, obj = directory / 'pair.c', directory / 'pair.o'
    path.write_text(source)
    subprocess.run(['../ido/ido5.3_recomp/cc', '-c', '-32', '-G', '0', '-signed',
                    '-non_shared', '-mips2', '-o32', '-Wab,-r4300_mul', *flags,
                    '-o', obj.relative_to(GAME), path.relative_to(GAME)], cwd=GAME, check=True)
    text, symbols, refs = parse_object(obj)
    assert not refs
    slots = [symbols[f'func_{entry:X}'] for entry in (DOT, LENGTH)]
    return text, [(s['value'], s['size']) for s in slots]


def single(x):
    return struct.unpack('>f', struct.pack('>f', x))[0]


def reference(a, b):
    products = [single(x*y) for x, y in zip(a, b)]
    return single(single(products[0]+products[1])+products[2])


def cases():
    # Cancellation and halfway cases distinguish different association orders.
    yield (2**24, 1, -(2**24)), (1, 1, 1)
    yield (4096, 1, 1), (0, 0, 0)
    yield (0, 0, 0), (-1, 2, 3)
    yield (3, -4, 12), (3, -4, 12)
    rng = Random(0xDADB0)
    for _ in range(252):
        yield tuple(single(rng.uniform(-128, 128)) for _ in range(3)), tuple(
            single(rng.uniform(-128, 128)) for _ in range(3))


def exercise(text, slots):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x150A0000, 0x10000)
    cpu.mem_map(DATA, 0x20000)
    cpu.mem_write(DOT, bytes(text))
    writes = []
    cpu.hook_add(UC_HOOK_MEM_WRITE, lambda uc, access, addr, size, val, user: writes.append(addr))
    depth = [0, 0]

    def track_stack(uc, address, size, user):
        depth[index] = max(depth[index], STACK - uc.reg_read(reg.UC_MIPS_REG_SP))

    cpu.hook_add(UC_HOOK_CODE, track_stack)
    misses = [0, 0]
    for a, b in cases():
        cpu.mem_write(DATA, struct.pack('>6f', *a, *b))
        for index, (offset, _) in enumerate(slots):
            expected = single(sqrt(reference(a, a))) if index else reference(a, b)
            cpu.reg_write(reg.UC_MIPS_REG_F0, 0x7FC00000)
            cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
            cpu.reg_write(reg.UC_MIPS_REG_RA, END)
            cpu.reg_write(reg.UC_MIPS_REG_A0, DATA)
            cpu.reg_write(reg.UC_MIPS_REG_A1, DATA+12)
            cpu.emu_start(DOT+offset, END, count=60)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
            result = cpu.reg_read(reg.UC_MIPS_REG_F0) & 0xFFFFFFFF
            misses[index] += result != int.from_bytes(struct.pack('>f', expected), 'big')
    assert not writes
    return misses, depth


def verify():
    target = retail()
    layout = [(0, 48), (48, 44)]
    assert exercise(target, layout) == ([0, 0], [0, 0])
    print('18 direct calls verified, retail passed 512 cases without a frame or writes')
    reordered = SOURCE.replace('x*x + y*y + z*z', 'z*z + y*y + x*x').replace(
        'a[0]*b[0] + a[1]*b[1] + a[2]*b[2]', 'a[2]*b[2] + a[1]*b[1] + a[0]*b[0]')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        for label, flags, source in [('optimized', ['-O2', '-g3'], SOURCE),
                                     ('register', ['-O1'], SOURCE), ('control', ['-O1'], reordered)]:
            text, slots = compile_pair(Path(directory), flags, source)
            misses, depths = exercise(text, slots)
            if label == 'control':
                assert all(misses), 'failed to detect reassociation'
            else:
                assert misses == [0, 0]
            differences = []
            for (pos, size), (start, expected_size) in zip(slots, layout):
                actual = text[pos:pos+size]
                expected = target[start:start+expected_size]
                differences.append(sum(actual[i:i+4] != expected[i:i+4]
                                       for i in range(0, max(size, expected_size), 4)))
            print(label, len(text), slots, 'errors', misses, 'stack depth', depths,
                  'word differences', differences, 'exact', text == target and slots == layout)


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
