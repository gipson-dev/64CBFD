"""Exercise linked effect activation through registration and expiry."""
from itertools import product
from pathlib import Path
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
TARGETS = {"build/src/game/generated_117490.c.o": [("func_150EA904", 64, 2)]}
REGISTER, EXPIRE, ENTRY = 0x15010680, 0x151C455C, 0x150EA904
TABLE, EFFECT, SLOT = 0x110000, 0x120000, 0xE0940


def guest(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0xDBEF4, struct.pack(">I", TABLE))
    visits = set()

    def step(machine, pc, size, data):
        if pc == ENTRY:
            calls.append((machine.reg_read(reg.UC_MIPS_REG_A0), machine.reg_read(reg.UC_MIPS_REG_A1)))
        if ENTRY <= pc < ENTRY+64:
            visits.add(pc)

    def run(pc, *args):
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        for r, value in zip((reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2), args):
            cpu.reg_write(r, value)
        cpu.emu_start(pc, STOP, count=200)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP

    cpu.hook_add(UC_HOOK_CODE, step)
    for installed, enabled, linked, expired, index, kind, flags in product(
            (0, 1), (0, 1), (0, 1), (0, 1), (0, 1, 7), (0, 0xDF, 0xE0, 0xFF), (0, 1, 2, 0xFC, 0xFF)):
        calls = []
        cpu.mem_write(SLOT, bytes(4))
        if installed:
            run(REGISTER)
            assert cpu.mem_read(SLOT, 4) == struct.pack(">I", ENTRY)
        arena = bytearray([0xA5]*1280)
        offset = index*160+0x72
        arena[offset:offset+2] = bytes([kind, flags])
        cpu.mem_write(TABLE, bytes(arena))
        effect = bytearray(160)
        effect[0] = enabled
        struct.pack_into(">I", effect, 0x84, TABLE + index*160 if linked else 0)
        struct.pack_into(">f", effect, 0x8C, 2.0-expired)
        cpu.mem_write(EFFECT, bytes(effect))
        run(EXPIRE, 0, EFFECT, 0x3F800000)
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1-expired
        struct.pack_into(">f", effect, 0x8C, 1.0-expired)
        assert cpu.mem_read(EFFECT, 160) == effect
        active = installed and enabled and linked and expired
        assert calls == ([(EFFECT+0x30, index)] if active else [])
        if active and kind == 0xE0:
            arena[offset+1] |= 3
        assert cpu.mem_read(TABLE, 1280) == arena
    assert visits == set(range(ENTRY, ENTRY+64, 4))
    print("960 expiry cases including 60 callback invocations, all 16 words reached")


HARNESS = r"""
static u8 arena[8*160];
static int run(void) {
    D_800DBEF4 = arena;
    func_15010680();
    for (int kind = 0; kind < 256; kind++) {
        for (int flags = 0; flags < 256; flags++) {
            int offset = (flags % 8)*160 + 0x72;
            arena[offset] = kind;
            arena[offset+1] = flags;
            D_800E0940(NULL, flags % 8);
            if (arena[offset] != kind || arena[offset+1] != (kind == 0xE0 ? flags | 3 : flags))
                return 1;
        }
    }
    return 0;
}
"""


def native(tmp):
    def function(path, name):
        text = (GAME / "src/game" / path).read_text()
        i = text.index("void " + name + "(")
        return text[i:text.index("\n}", i)+2] + "\n"

    code = "#include <ultra64.h>\nu8 *D_800DBEF4;\n"
    for path, identifier in (("functions.h", "func_150EA904("), ("variables.h", "D_800E0940")):
        lines = (GAME / "include" / path).read_text().splitlines()
        decl, = [line for line in lines if identifier in line]
        code += decl.removeprefix("extern ") + "\n"
    code += function("done/game_3DB30.c", "func_15010680")
    code += function("generated_117490.c", "func_150EA904")

    def run(opt, source):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(source + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=10).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, code) == 0
    for old, new in [("== 0xE0", "== 0xE1"), ("| 3;", "| 1;"), ("& ~3", "& 0"),
                     ("pad74[0x2C]", "pad74[0x2B]")]:
        assert run("-O2", code.replace(old, new)) == 1
    print("65536 kind and flag combinations per native profile, four mutations rejected")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    text = sections[".game"][1]
    assert text == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    guest(text)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
