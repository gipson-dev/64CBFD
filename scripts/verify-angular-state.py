"""Check effect method 6 through the Game dispatcher and as native 32-bit C."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler

BASE, DISPATCH, UPDATE = 0x15000000, 0x15154C90, 0x150AFBF4
WRAP, SINE = 0x15144B68, 0x15047D60
SP, EFFECT = 0x801F0000, 0x80110000
CASES = list(itertools.product((-9, -1, 0, 2, 8), (-4, 0, 3), (-1, 0, 0.25, 2),
                               (-2, 0, 4), (-5, 1)))


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write
    calls = []

    def hook(cpu, pc, size, user):
        if pc == UPDATE:
            assert read(reg.UC_MIPS_REG_A0) == EFFECT
            assert read(reg.UC_MIPS_REG_RA) == 0x15154D04
            # Poison the unused incoming argument. Only the effect is an input.
            write(reg.UC_MIPS_REG_A1, 0xDEADBEEF)
            calls.append(pc)
            return
        bits = read(reg.UC_MIPS_REG_F12) & 0xFFFFFFFF
        arg, = struct.unpack(">f", bits.to_bytes(4, "big"))
        assert cpu.mem_read(0x110078, 4) == struct.pack(">f", arg)
        calls.append((pc, arg))
        # Distinct deterministic helper results isolate call order and stores.
        result = arg + 1 if pc == WRAP else arg * 0.5
        write(reg.UC_MIPS_REG_F0, int.from_bytes(struct.pack(">f", result), "big"))
        write(reg.UC_MIPS_REG_A0, 0)
        write(reg.UC_MIPS_REG_V1, 0)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for pc in (UPDATE, WRAP, SINE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    for angle, speed, step, amplitude, offset in CASES:
        calls.clear()
        block = bytearray(b"\xA5" * 0x80)
        block[0x24:0x26] = b"\0\0"
        block[0x68] = 0xF6
        struct.pack_into(">4f", block, 0x70, offset, amplitude, angle, speed)
        cpu.mem_write(0x110000, bytes(block))
        cpu.mem_write(0xBE9A4, struct.pack(">f", step))
        write(reg.UC_MIPS_REG_A0, EFFECT)
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, BASE)
        cpu.emu_start(DISPATCH, BASE, count=128)
        assert read(reg.UC_MIPS_REG_PC) == BASE and read(reg.UC_MIPS_REG_SP) == SP
        a = angle + speed * step
        assert calls == [UPDATE, (WRAP, a), (SINE, a + 1)]
        struct.pack_into(">f", block, 0x78, a + 1)
        struct.pack_into(">f", block, 0x10, (a + 1) * 0.5 * amplitude + offset)
        assert cpu.mem_read(0x110000, len(block)) == block


def native():
    src = (GAME / "src/game/generated_DC6B0.c").read_text()
    types = re.search(r"typedef struct \{\s+f32 offset;.*?} AngularState;", src, re.S)[0]
    body = re.search(r"^s32 func_150AFBF4\(.*?^}", src, re.S | re.M)[0]
    prefix = "typedef unsigned char u8; typedef int s32; typedef float f32;\n" + types + r"""
_Static_assert(__builtin_offsetof(AngularState, output) == 0x10, "output");
_Static_assert(__builtin_offsetof(AngularState, values) == 0x70, "motion");
_Static_assert(sizeof(AngularState) == 0x80, "effect");
static float D_800BE9A4;
static int phase;
static AngularState state;
static float func_15144B68(float a) {
    phase = phase == 0 && state.values.angle == a ? 1 : -1;
    return a + 1;
}
static float sinf(float a) {
    phase = phase == 1 && state.values.angle == a ? 2 : -1;
    return a * 0.5f;
}
static const float cases[][5] = {
""" + "".join("{" + ",".join(map(str, row)) + "},\n" for row in CASES) + "};\n"
    runner = r"""
static int check(void) {
    s32 (*method)(u8 *) = func_150AFBF4;
    for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
        const float *p = cases[i];
        state.values = (AngularMotion){p[4], p[3], p[0], p[1]};
        D_800BE9A4 = p[2];
        phase = 0;
        float a = p[0] + p[1] * p[2] + 1;
        if (method((u8 *)&state) != 1 || phase != 2 || state.values.angle != a ||
            state.output != a * 0.5f * p[3] + p[4]) return 1;
    }
    return 0;
}
void _start(void) {
    int status = check();
    __asm__ volatile ("int $0x80" : : "a"(1), "b"(status) : "memory");
    __builtin_unreachable();
}
"""
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, candidate):
            subprocess.run(["gcc", "-m32", "-nostdlib", "-static", "-fno-pie",
                            "-Werror", "-fno-builtin", opt, "-x", "c",
                            "-", "-o", exe], text=True, input=prefix + candidate + runner, check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, body) == 0
        for old, new in [("+=", "-="), ("* values->amplitude", "+ values->amplitude"),
                         ("return 1", "return 0")]:
            assert run("-O2", body.replace(old, new)) == 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_DC6B0.c.o": [("func_150AFBF4", 116, 4)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == retail
    assert struct.unpack_from(">I", retail[1], 0x8008ACC8 + 6 * 4 - 0x80082B20)[0] == UPDATE
    guest(*retail)
    guest(*linked)
    native()
    print(len(CASES), "cases per image and native profile, three negative controls")
