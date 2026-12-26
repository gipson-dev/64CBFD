"""Check the impact heading's raw IDO literals, caller bindings and turn wrap."""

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

ENTRY = 0x151D42E8
NAME = "func_151D42E8"
SOURCE = "src/game/generated_200930.c"
OBJ = "build/" + SOURCE + ".o"
SCALE = 10430.3779296875


def linked_code():
    check_compiler({OBJ: [(NAME, 288, 6)]})
    raw, refs = payload(GAME / OBJ, NAME)
    for offset, word in [(0x94, 0x3C018000), (0xBC, 0x25E2C000)]:
        assert offset not in refs and struct.unpack_from(">I", raw, offset)[0] == word
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code = struct.pack(">72I", *bound_blob(raw, refs, symbols))
    for addr, data in [(ENTRY, code), (0x151C16F8, None), (0x151C1718, None)]:
        if data is None:
            data = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
        offset = elf_slot_offset(elf, addr, len(data))
        pos = addr - 0x15000000 + 0x2D4B0
        assert elf[offset:offset + len(data)] == rom[pos:pos + len(data)] == data
    scale = symbols["D_800AB1D0"]
    start = elf_slot_offset(elf, scale, 4)
    assert elf[start:start + 4] == struct.pack(">f", SCALE)
    return code, symbols


def guest(code, symbols):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0, 0x100000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(symbols["D_800AB1D0"] & 0x1FFFFFFF, struct.pack(">f", SCALE))
    status = reg.UC_MIPS_REG_CP0_STATUS
    cpu.reg_write(status, cpu.reg_read(status) | 0x20000000)
    # Return a controlled angle from the helper and stop at submission.
    cpu.mem_write(symbols["func_150484A0"], struct.pack(">3I", 0x44870000, 0x03E00008, 0))
    cpu.mem_write(0x10000, struct.pack(">3f", 2, 3, 4))
    sp = 0x30000
    for command in (0x24, 0x25):
        for i in range(-1, 1025):
            angle = struct.pack(">f", i * 6.283185307179586 / 1024)
            scaled = struct.unpack(">f", struct.pack(">f", struct.unpack(">f", angle)[0] * SCALE))[0]
            heading = 0 if i < 0 else ((int(scaled) - 16384) & 65535) | 1
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_A0, 0x10000)
            cpu.reg_write(reg.UC_MIPS_REG_A1, 0 if i < 0 else 0x10000)
            cpu.reg_write(reg.UC_MIPS_REG_A2, symbols["D_800CC2D0"] + 3 * 812)
            cpu.reg_write(reg.UC_MIPS_REG_A3, int.from_bytes(angle, "big"))
            cpu.mem_write(sp + 16, struct.pack(">I", command))
            target = symbols["func_1505D1C4"]
            cpu.emu_start(ENTRY, target, count=128)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == target
            assert cpu.reg_read(reg.UC_MIPS_REG_A3) == command
            assert struct.unpack(">4I", cpu.mem_read(sp - 24, 16)) == (3, heading, 0, 0), i
    print("2052 guest impact cases passed")


DRIVER = """
#include <ultra64.h>
#include "structs.h"
static struct127 D_800CC2D0[4];
static f32 D_800AB1D0 = 10430.3779296875f;
static f32 angleInput;
static s32 calls, error, mode;
static u16 expected;
static f32 func_150484A0(f32 x, f32 z) {
    if (x != 2 || z != 4) error = 1;
    return angleInput;
}
static s32 func_1505D1C4(f32 x, f32 y, f32 z, s32 cmd, s32 index, u16 heading, s32 a, s32 b) {
    if (x != 2 || y != 3 || z != 4 || cmd != mode || index != 3 || heading != expected || a || b)
        error = 1;
    calls++;
    return 0;
}
@body
static int run(void) {
    struct17 point = {2,3,4};
    int i;
    for (i = -1; i <= 65536; i++) {
        mode = 0x24 + (i & 1);
        angleInput = (f32)i / D_800AB1D0;
        expected = i < 0 ? 0 : (((u32)(angleInput * D_800AB1D0) + 49152U) | 1);
        func_151D42E8(&point, i < 0 ? 0 : &point, D_800CC2D0 + 3, 0, mode);
    }
    return error || calls != 65538;
}
"""


def native():
    source = (GAME / SOURCE).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path, exe = Path(tmp) / "impact.c", Path(tmp) / "impact"
        for wrong in (False, True):
            variant = body.replace("- 0x4000", "- 0x2000") if wrong else body
            path.write_text(DRIVER.replace("@body", variant) + START)
            for opt in ("-O0", "-O2", "-O3"):
                subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe], timeout=5).returncode == int(wrong)
    print("65538 native cases and wrong-turn controls passed at O0/O2/O3")


if __name__ == "__main__":
    guest(*linked_code())
    native()
