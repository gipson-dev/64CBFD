"""Check the timed HUD fade and effect height through their retail callback tables."""
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {
    "build/src/game/generated_215960.c.o": [("func_151EC178", 120, 6)],
    "build/src/game/generated_1B81D0.c.o": [("func_1518B1D8", 140, 0)],
}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    color, draw = 0x1504332C, 0x15042D94
    obj, strings, message = 0x110000, 0x120000, 0x130000
    calls = []

    def service(cpu, pc, size, context):
        args = tuple(read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                        reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3))
        calls.append((pc, args))
        write(reg.UC_MIPS_REG_A0, 0)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for address in (color, draw):
        cpu.hook_add(UC_HOOK_CODE, service, begin=address, end=address)

    def invoke(entry, target):
        pc = int.from_bytes(cpu.mem_read(entry, 4), "big")
        assert pc == target
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, obj)
        cpu.emu_start(pc, STOP, count=100)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        return read(reg.UC_MIPS_REG_V0)

    cpu.mem_write(0xE0BD8, struct.pack(">I", strings))
    cpu.mem_write(strings + 116 * 4, struct.pack(">I", message))
    for timer in [*range(1000, 2020), -2147483648, 0, 268436957, 2147483647]:
        calls.clear()
        cpu.mem_write(0xE0A90, struct.pack(">i", timer))
        assert invoke(0x8FFF8, 0x151EC178) == obj
        alpha = ((timer - 1500) * 8) & 0xFFFFFFFF
        if 256 <= alpha < 0x80000000:
            alpha = 255
        expected = [(color, (255, 255, 255, alpha & 255)), (draw, (220, 304, 1, message))]
        assert calls == (expected if timer > 1500 else [])

    for limit in (-32768, -1, 0, 1, 31, 63, 64, 32767):
        for n in range(-8, 120):
            delta = n * 5 + 0.75
            buf = bytearray(0x174)
            struct.pack_into(">f", buf, 0x3C, delta + 32)
            struct.pack_into(">f", buf, 0x170, 32)
            struct.pack_into(">h", buf, 0x64, limit)
            buf[0x70] = 0xAB
            cpu.mem_write(obj, bytes(buf))
            ok = delta >= 0 and limit >= 0
            assert invoke(0x89924, 0x1518B1D8) == int(ok)
            if ok:
                buf[0x70] = min(255, limit * 4, int(delta) // 2)
            assert cpu.mem_read(obj, len(buf)) == buf


def native():
    unit = (GAME / "src/game/generated_1B81D0.c").read_text()
    layout = unit[unit.index("typedef struct {"):unit.index("} Func1518B1D8Object;") + len("} Func1518B1D8Object;")]
    source = '#include <ultra64.h>\n#include "cbfd_function_names.h"\n' + layout + r"""
static s32 D_800E0A90;
static u8 *strings[117], **D_800E0BD8 = strings;
static u8 message;
static int stage, bad, expected;
static void func_1504332C(u8 r, u8 g, u8 b, u8 a) {
    if (stage++ != 0 || r != 255 || g != 255 || b != 255 || a != expected) bad = 1;
}
static void func_15042D94(s32 x, s32 y, u8 style, u8 *text, ...) {
    if (stage++ != 1 || x != 220 || y != 304 || style != 1 || text != &message) bad = 1;
}
"""
    for obj, ((name, _, _),) in TARGETS.items():
        unit = (GAME / obj.removeprefix("build/").removesuffix(".o")).read_text()
        source += re.search(r"^\w+ [*]?" + name + r"\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0] + "\n"
    source += r"""
static int run(void) {
    static Gfx list;
    static Func1518B1D8Object effect;
    static const int limits[] = {-32768, -1, 0, 1, 31, 63, 64, 32767};
    static const int extremes[] = {-2147483647-1, 0, 268436957, 2147483647};
    strings[116] = &message;
    for (int i = 0; i < 1024; i++) {
        stage = 0;
        D_800E0A90 = i < 1020 ? i + 1000 : extremes[i - 1020];
        int alpha = (int)(((u32)D_800E0A90 - 1500u) * 8u);
        expected = alpha > 255 ? 255 : (alpha & 255);
        if (drawTimedHudFade(&list) != &list || bad || stage != (D_800E0A90 > 1500 ? 2 : 0)) return 1;
        int limit = limits[i / 128], delta = ((i % 128) - 8) * 5;
        effect.unk3C = delta + 32.75f;
        effect.unk170 = 32;
        effect.unk64 = limit;
        effect.unk70 = -85;
        int ok = limit >= 0 && delta >= 0;
        int value = delta / 2;
        if (value > 4 * limit) value = 4 * limit;
        if (value > 255) value = 255;
        if (updateEffectHeightByte(&effect) != ok || (u8)effect.unk70 != (ok ? value : 171)) return 2;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new, code in [("0A90 > 1500", "0A90 >= 1500", 1),
                               ("D_800E0BD8[116]", "D_800E0BD8[115]", 1),
                               ("unk64 * 4", "unk64 * 3", 2)]:
            assert old in source.split("static int run(void)")[0]
            assert run("-O2", source.replace(old, new, 1)) == code, old


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == retail
    guest(*retail)
    guest(*linked)
    native()
    print("1024 fade and 1024 height cases per image and native profile, three controls")
