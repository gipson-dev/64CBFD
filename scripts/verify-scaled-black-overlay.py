"""Check the scaled black overlay callback and its complete retail draw path."""
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_131620.c"
ENTRY, DRAW, STOP = 0x1510448C, 0x1517F08C, 0x151FFF00


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    assert rom[0x2313C0:0x2313C4] == struct.pack(">I", ENTRY)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    for addr, size in [(ENTRY, 104), (DRAW, 788)]:
        off = elf_slot_offset(elf, addr, size)
        pos = addr - 0x15000000 + 0x2D4B0
        body = elf[off:off+size]
        assert body == rom[pos:pos+size]
        cpu.mem_write(addr, body)
    cpu.mem_write(0xBE628, struct.pack(">I", 0x80030000))
    cpu.mem_write(0x30024, struct.pack(">4f", 5.5, 180.25, 4.25, 200.75))
    write, read = cpu.reg_write, cpu.reg_read
    for channel in (-32768, -1, 0, 1, 32767):
        for value in range(256):
            cpu.mem_write(0x2201B, bytes([value]))
            cpu.mem_write(0x2001C, b"X" * 48)
            write(reg.UC_MIPS_REG_RA, STOP)
            write(reg.UC_MIPS_REG_SP, 0x801F0000)
            write(reg.UC_MIPS_REG_A0, 0x80020020)
            # The gated path must never dereference the record.
            write(reg.UC_MIPS_REG_A1, 0x80022000 if channel == 0 else 0x60000000)
            write(reg.UC_MIPS_REG_A2, channel & 0xFFFFFFFF)
            cpu.emu_start(ENTRY, STOP, count=300)
            assert read(reg.UC_MIPS_REG_PC) == STOP
            assert read(reg.UC_MIPS_REG_SP) == 0x801F0000
            draw = channel == 0 and value != 0
            assert read(reg.UC_MIPS_REG_V0) == 0x80020020 + 40 * draw
            expected = struct.pack(">10I", 0xE7000000, 0, 0xFCFFFFFF, 0xFFFDF6FB,
                                   0xFA000000, value * 63 // 256, 0xEF002CFF, 0x00504344,
                                   0xF6000000 | 200 << 14 | 180 << 2, 4 << 14 | 5 << 2)
            assert cpu.mem_read(0x2001C, 48) == b"XXXX" + (expected if draw else b"X"*40) + b"XXXX"
    print("1280 MIPS cases including 255 complete overlay packets")


def native():
    src = (GAME / OWNER).read_text()
    start = src.index("s32 func_1510448C(")
    body = src[start:src.index("\n}", start)+2]
    code = r"""
#include <ultra64.h>
static int calls, alpha, bad;
static Gfx buffer[6];
Gfx *func_1517F08C(Gfx *out, s32 a, s32 r, s32 g, s32 b, s32 channel) {
    calls++;
    alpha = a;
    bad = out != buffer || r || g || b || channel;
    return buffer + 5;
}
""" + body + r"""
static int run(void) {
    u8 record[32] = {0};
    for (int gate = -1; gate <= 1; gate++) {
        for (int i = 0; i < 256; i++) {
            int draw = !gate && i;
            calls = bad = 0;
            record[27] = i;
            s32 out = func_1510448C((s32)buffer, gate ? NULL : record, gate);
            if (out != (s32)(buffer + 5 * draw) || bad || calls != draw ||
                (draw && alpha != i * 63 / 256)) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path, exe = Path(folder)/"test.c", Path(folder)/"test"

        def run(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(code, opt) == 0
        for old, new in [("* 63)", "* 64)"), ("0x1B", "0x1A"), ("== 0)", "<= 4)")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("768 native cases per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_1510448C", 104, 1)]})
    guest()
    native()
