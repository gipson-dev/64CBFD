"""Exercise actor height classification directly and via the effect updater."""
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
TARGETS = {"build/src/game/generated_185560.c.o": [
    ("func_15159084", 156, 2), ("func_15158D2C", 632, 11)]}
ENTRY, CALLER, OWNER, RECORD = 0x15159084, 0x15158D2C, 0x120000, 0x110000


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    assert struct.unpack(">f", cpu.mem_read(0xA63A0, 4)) == (-10000.0,)
    read, write = cpu.reg_read, cpu.reg_write
    visited = set()

    def step(machine, pc, size, unused):
        visited.add(pc)
        if pc == ENTRY:
            calls.append((read(reg.UC_MIPS_REG_A0), read(reg.UC_MIPS_REG_A1) & 255))
        if pc == 0x151592B8:  # Isolate the unrelated actor-type classifier.
            write(reg.UC_MIPS_REG_V0, 0)
            write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, step)
    for mode, flags, marker, height, y in product(
            (0, 1, 2, 3, 4, 255), (0, 2, 8, 10, 21, 0xFFFFFFFF),
            (0, 255), (-10001, -10000, -9999, 0, 100), (-10001, -10000, 0, 100)):
        actor = bytearray(0x32C)
        struct.pack_into(">f", actor, 0x18, y)
        struct.pack_into(">f", actor, 0x118, height)
        actor[0x137] = marker
        struct.pack_into(">I", actor, 0x184, flags)
        cpu.mem_write(OWNER, bytes(actor))
        expected = int(mode not in (2, 3) and (
            (height == -10000 and not flags & 10) or height < y or marker != 0))
        record = bytearray(88)
        struct.pack_into(">I", record, 24, OWNER)
        record[29] = mode
        cpu.mem_write(RECORD, bytes(record))
        for pc in (ENTRY, CALLER):
            calls = []
            write(reg.UC_MIPS_REG_SP, SP)
            write(reg.UC_MIPS_REG_RA, STOP)
            write(reg.UC_MIPS_REG_A0, OWNER if pc == ENTRY else RECORD)
            write(reg.UC_MIPS_REG_A1, 0xDEADBE00 | mode)
            cpu.emu_start(pc, STOP, count=500)
            assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
            assert calls == [(OWNER, mode)]
            assert cpu.mem_read(OWNER, len(actor)) == actor
            if pc == ENTRY:
                assert read(reg.UC_MIPS_REG_V0) == expected
        lower = 2 if expected else int(mode in (2, 3) or height > 35)
        third = int(not expected and (not lower or (mode not in (2, 3) and height-75 < y)))
        record[32:44] = actor[20:32]
        record[44:48] = bytes([expected, lower, third, int(y != 0)])
        assert cpu.mem_read(RECORD, 88) == record
    # Both taken branch-likely paths load y in their delay slots and skip +0x64.
    missing = set(range(ENTRY, ENTRY+156, 4)) - visited
    assert missing == {ENTRY + 0x64}, sorted(hex(pc-ENTRY) for pc in missing)
    print("1440 direct and 1440 caller cases, 38 reachable words exercised")


HARNESS = r"""
static struct127 actor;
static f32 heights[] = {-10001, -10000, -9999, 0, 100};
static int run(void) {
    for (int mode = 0; mode < 256; mode++)
    for (int flags = 0; flags < 32; flags++)
    for (int marker = 0; marker <= 1; marker++)
    for (int i = 0; i < 5; i++)
    for (int j = 0; j < 5; j++) {
        actor.unk184 = flags;
        actor.unk137 = marker * 255;
        actor.unk118 = heights[i];
        actor.y_position = heights[j];
        int expected = mode != 2 && mode != 3 &&
            ((i == 1 && !(flags & 10)) || i < j || marker);
        if (func_15159084((u8 *)&actor, mode) != expected) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_185560.c").read_text()
    start = source.index("s32 func_15159084(u8 *owner")
    body = source[start:source.index("\n}", start)+2]
    header = '#include <ultra64.h>\n#include "structs.h"\nf32 D_800A63A0 = -10000.0f;\n'

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("0xA)", "0x8)"), ("< actor", "<= actor"),
                     ("classification == 3", "classification == 4"), ("unk137 != 0", "unk137 == 0")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("409600 cases per native profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    guest(text, data)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
