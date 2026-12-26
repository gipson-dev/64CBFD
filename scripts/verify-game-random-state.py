"""Verify the 30-bit state recurrence and its retail call sites."""
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x151EF610
MASK = (1 << 30) - 1


def images():
    obj = "build/src/game/generated_21CAC0.c.o"
    name = "func_151EF610"
    check_compiler({obj: [(name, 44, 4)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code = struct.pack(">11I", *bound_blob(*payload(GAME / obj, name), symbols))
    at = elf_slot_offset(elf, ENTRY, 44)
    assert elf[at:at+44] == code == rom[0x21CAC0:0x21CAEC]
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    sites = [i for i in range(0x2D4B0, 0x22F000, 4) if rom[i:i+4] == call]
    assert len(sites) == 60
    for pos in sites:
        at = elf_slot_offset(elf, pos - 0x2D4B0 + 0x15000000, 4)
        assert elf[at:at+4] == call
    return code


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(ENTRY & ~4095, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.reg_write(reg.UC_MIPS_REG_RA, 0x40000)
    for high in range(4):
        for low in (0, 1, 2, 16383, 16384, 65535, MASK-1, MASK):
            seed = (high << 30) | low
            cpu.mem_write(0x9196C, struct.pack(">III", 11, seed, 19))
            for _ in range(128):
                cpu.emu_start(ENTRY, 0x40000, count=16)
                seed = (4*seed*seed + 5*seed + 1) & MASK
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x40000
                assert cpu.reg_read(reg.UC_MIPS_REG_V0) == seed
                assert cpu.mem_read(0x9196C, 12) == struct.pack(">III", 11, seed, 19)
    print("4096 guest transitions passed")


DRIVER = r"""
#include <ultra64.h>
static u32 D_80091970;
@body
static int run(void) {
    u32 i, x, expected;
    for (i = 0; i < 65536; i++) {
        D_80091970 = i * 0x9E3779B9u;
        x = D_80091970 & 0x3FFFFFFFu;
        expected = (4u*x*x + 5u*x + 1u) & 0x3FFFFFFFu;
        if ((u32)func_151EF610() != expected || D_80091970 != expected) return 1;
    }
    return 0;
}
"""


def native():
    src = (GAME / "src/game/generated_21CAC0.c").read_text()
    body = src[src.index("s32 func_151EF610(void)"):]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path, exe = Path(tmp) / "test.c", Path(tmp) / "test"
        for variant in (body, body.replace("+ 3)", "+ 4)"), body.replace("D_80091970 = result;", "")):
            path.write_text(DRIVER.replace("@body", variant) + START)
            for opt in ("-O0", "-O2", "-O3"):
                subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("65536 native seeds and two negative controls passed at O0/O2/O3")


if __name__ == "__main__":
    guest(images())
    native()
