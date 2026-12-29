"""Check point-batch translation against the linked US matrix kernel."""
import ctypes
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15145DB4"
ENTRY = 0x15145DB4
CALLER = 0x1518CD20
SOURCE = "src/game_16EE20.c"
KERNEL = 0x150A7960
ROTATION = 0x150A8050

def check_build(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and obj + ".compact " in line)
    raw = tmp / "batch.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, reloc = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 240 and refs == reloc and len(refs) == 2
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = {int(r["offset"], 16): (int(r["expected"], 16), int(r["replacement"], 16))
                  for r in csv.DictReader(stream) if r["function"] == NAME}
    assert len(guards) == 11
    assert guards == {i: (a, b) for i, a, b in zip(range(0, 240, 4), struct.unpack(">60I", code),
                                                   struct.unpack(">60I", fitted)) if a != b}
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    assert symbols[NAME] == ENTRY
    for address, size in [(ENTRY, 240), (CALLER, 0x4A0), (KERNEL, 160)]:
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x14FD2B50
        assert elf[pos:pos+size] == rom[offset:offset+size]
    assert struct.pack(">60I", *bound_blob(fitted, reloc, symbols)) == rom[0x173264:0x173354]
    offset_of_caller = CALLER - 0x14FD2B50
    assert struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)) in rom[offset_of_caller:offset_of_caller+0x4A0]
    image = rom[0x2D4B0:0x22D4B0]
    raw_image = bytearray(image)
    start = ENTRY - 0x15000000
    raw_image[start:start + len(code)] = struct.pack(">60I", *bound_blob(code, refs, symbols))
    return image, bytes(raw_image)


def guest(image):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image)
    cpu.mem_write(ROTATION, struct.pack(">II", 0x03E00008, 0))
    status = reg.UC_MIPS_REG_CP0_STATUS
    cpu.reg_write(status, cpu.reg_read(status) | 0x20000000)

    def identity(cpu, pc, size, data):
        matrix = cpu.reg_read(reg.UC_MIPS_REG_A0)
        cpu.mem_write(matrix, struct.pack(">16f", *(int(i % 5 == 0) for i in range(16))))

    cpu.hook_add(UC_HOOK_CODE, identity, begin=ROTATION, end=ROTATION)

    def run(offsets, points, count):
        cpu.mem_write(0x10000, struct.pack(">16x3h", *offsets))
        cpu.mem_write(0x20000, struct.pack(">108f", *points))
        cpu.mem_write(0x30000, bytes(444))
        for i, value in enumerate([0x10000, 0x20000, 0x30000, count]):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x90000)
        cpu.emu_start(ENTRY, 0x90000, count=4000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x90000
        return struct.unpack(">111f", cpu.mem_read(0x30000, 444))
    return run


def native(tmp, opt):
    text = (GAME / SOURCE).read_text()
    start = text.index("void " + NAME + "(")
    body = text[start:text.index("\n}", start)+2]
    lib = tmp / (opt + ".so")
    header = """
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;
typedef struct { float unk0, unk4, unk8; } struct17;
void func_150A8050(float m[][4], float x, float y, float z) {
    for (int i=0; i<4; ++i) for (int j=0; j<4; ++j) m[i][j] = i == j;
}
void func_150A7960(float m[][4], float x, float y, float z, float *a, float *b, float *c) {
    *a = x + m[3][0]; *b = y + m[3][1]; *c = z + m[3][2];
}
"""
    subprocess.run(["cc", opt, "-shared", "-fPIC", "-x", "c", "-", "-o", lib],
                   input=header+body, text=True, check=True)
    fn = getattr(ctypes.CDLL(str(lib)), NAME)
    fn.restype = None

    def run(offsets, points, count):
        out = (ctypes.c_float * 111)()
        fn(struct.pack("=16x3h", *offsets), (ctypes.c_float * 108)(*points), out, count)
        return tuple(out)
    return run


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        points = [i * 0.25 - 10 for i in range(108)]
        for run in [*(guest(image) for image in check_build(tmp)), *(native(tmp, o) for o in ("-O0", "-O2", "-O3"))]:
            for count in range(-1, 37):
                for offsets in [(0, 0, 0), (-32768, 1, 32767), (9, -17, -131)]:
                    expected = [v + offsets[i % 3] if i < count * 3 else 0 for i, v in enumerate(points)]
                    assert run(offsets, points, count) == tuple(expected + [0] * 3)
    print("114 cases each on retail and unguarded MIPS and three native profiles")
