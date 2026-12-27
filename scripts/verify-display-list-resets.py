"""Verify the four single-command display-list helpers in the linked US build."""
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

TARGETS = {
    "build/src/game/generated_13AE20.c.o": [("func_1510E634", 52, 2)],
    "build/src/game/generated_193E50.c.o": [("func_15166FD8", 52, 2)],
    "build/src/game/generated_C1D70.c.o": [("func_15094F40", 48, 4), ("func_15096934", 48, 4)],
}


def guest(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    stop = 0x15001000
    for pc, opcode, address in (
        (0x1510E634, 0xDA380003, 0x80089470),
        (0x15166FD8, 0xDA380003, 0x80089470),
        (0x15094F40, 0xDE000000, 0x800873D0),
        (0x15096934, 0xDE000000, 0x80087408),
    ):
        for i in range(16):
            cursor = 0x100000 + 8 * i
            cpu.mem_write(cursor - 8, b"\x57" * 24)
            cpu.mem_write(0xD2CA0, b"\xab" * 4)
            cpu.mem_write(0xD2DA8, b"\xcd" * 4)
            cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            cpu.reg_write(reg.UC_MIPS_REG_A0, cursor)
            cpu.reg_write(reg.UC_MIPS_REG_A1, 0x11111111 * i)
            cpu.reg_write(reg.UC_MIPS_REG_A2, 255 - i)
            cpu.emu_start(pc, stop, count=16)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == cursor + 8
            packet = struct.pack(">II", opcode, address)
            assert cpu.mem_read(cursor - 8, 24) == b"\x57" * 8 + packet + b"\x57" * 8
            assert cpu.mem_read(0xD2CA0, 4) == (bytes(4) if pc == 0x15094F40 else b"\xab" * 4)
            assert cpu.mem_read(0xD2DA8, 4) == (b"\xcd\xcd\xcd\0" if pc == 0x15096934 else b"\xcd" * 4)


def native():
    parts = ["#include <ultra64.h>", "u8 D_80089470[64], D_800873D0[8], D_800D2DAB;",
             "u32 D_80087408, D_800D2CA0;"]
    for path, funcs in TARGETS.items():
        source = (GAME / path[6:-2]).read_text()
        if len(funcs) == 2:
            parts.append(source[source.index("#define APPEND_VIEW_LIST"):source.index("\nu32 *func_15094F40")])
        for name, _, _ in funcs:
            start = source.rindex("\n", 0, source.index(name + "(")) + 1
            parts.append(source[start:source.index("\n}", start) + 2])
    parts.append(r"""
static int run(void) {
    Gfx matrix[2];
    u32 words[6] = {1, 2, 3, 4, 5, 6};
    D_800D2CA0 = 42;
    D_800D2DAB = 255;
    if (func_1510E634(matrix, -1, 3) != matrix + 1 ||
        func_15166FD8(matrix + 1, 255, 42) != matrix + 2) return 1;
    for (int i = 0; i < 2; ++i)
        if (matrix[i].words.w0 != 0xDA380003 || matrix[i].words.w1 != (u32)D_80089470) return 2;
    if (D_800D2CA0 != 42 || D_800D2DAB != 255) return 3;
    if (func_15094F40(words + 1) != words + 3 || D_800D2CA0 || D_800D2DAB != 255) return 4;
    if (func_15096934((u8 *)(words + 3)) != (u8 *)(words + 5) || D_800D2DAB) return 5;
    if (words[0] != 1 || words[1] != 0xDE000000 || words[2] != (u32)D_800873D0 ||
        words[3] != 0xDE000000 || words[4] != (u32)&D_80087408 || words[5] != 6) return 6;
    return 0;
}
""")
    parts.append(START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start"))
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        src, exe = Path(folder) / "test.c", Path(folder) / "test"
        src.write_text("\n".join(parts))
        for opt in ("-O0", "-O2", "-O3"):
            for alias in ("-fstrict-aliasing", "-fno-strict-aliasing"):
                subprocess.run(native_command(opt) + [alias, str(src), "-o", str(exe)], cwd=GAME.parent, check=True)
                subprocess.run([str(exe)], check=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    linked = sections[".game"][1]
    assert linked == retail
    # The matrix callbacks are table entries. The two list helpers have direct callers.
    data = sections[".game_data"][1]
    for offset, target in ((0x230EC4, 0x1510E634), (0x23022C, 0x15166FD8)):
        assert struct.unpack_from(">I", data, offset - 0x2275E0)[0] == target
    for target, callers in (
        (0x15094F40, [0x15090070]),
        (0x15096934, [0x15019B9C, 0x15090080, 0x15155DC8, 0x151EC388, 0x151ED1C8]),
    ):
        jal = 0x0C000000 | ((target >> 2) & 0x03FFFFFF)
        assert [0x15000000 + i * 4 for i, (word,) in enumerate(struct.iter_unpack(">I", linked))
                if word == jal] == callers
    guest(retail)
    guest(linked)
    native()
    print("50 raw words, 12 relocations, 64 guest cases per image, 6 native UBSan profiles")
