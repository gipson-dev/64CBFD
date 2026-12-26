"""Exercise the scaled record update directly and via the actor command dispatcher."""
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
TARGETS = {"build/src/game/generated_61D10.c.o": [("func_15034EB4", 108, 4)]}
ENTRY, CALLER, ACTORS, RECORDS = 0x15034EB4, 0x150345E4, 0x800CC2D0, 0x110000


def single(value):
    return struct.unpack(">f", struct.pack(">f", value))[0]


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    factor, = struct.unpack(">f", cpu.mem_read(0x97D60, 4))
    registers = (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2)
    visited = set()

    def step(machine, pc, size, unused):
        visited.add(pc)
        if pc == ENTRY:
            calls.append(tuple(machine.reg_read(r) for r in registers))

    cpu.hook_add(UC_HOOK_CODE, step)
    for slot, scale, multiplier, route in product(
            (0, 1, 25), (-32768, -37, -1, 0, 1, 37, 32767),
            (-2.5, 0.0, 0.25, 1.0, 3.75), range(5)):
        first, second = [(0, -1), (4, 4), (11, 0), (10, 11), (10, 11)][route]
        actor = ACTORS + slot*0x32C
        state = bytearray(0x32C)
        state[4] = 0x70
        struct.pack_into(">f", state, 0x14C, multiplier)
        struct.pack_into(">I", state, 0x1D4, RECORDS if route != 4 else 0)
        cpu.mem_write(actor & 0x1FFFFFFF, bytes(state))
        cpu.mem_write(0xC3EF0, struct.pack(">h", scale))
        records = bytearray([0xBD] * (12*64))
        for n in range(12):
            struct.pack_into(">f", records, 64*n+52, n*1.25-7.0)
        cpu.mem_write(RECORDS, bytes(records))
        calls = []
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        args = (slot,) if route >= 3 else (actor, first, second & 0xFFFFFFFF)
        for r, value in zip(registers, args):
            cpu.reg_write(r, value)
        cpu.emu_start(CALLER if route >= 3 else ENTRY, STOP, count=200)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert calls == ([] if route == 4 else [(actor, first, second & 0xFFFFFFFF)])
        if route != 4 and scale:
            amount = single(single(scale * factor) * multiplier)
            for n in (first, second):
                if n != -1:
                    at = n*64+52
                    value, = struct.unpack_from(">f", records, at)
                    struct.pack_into(">f", records, at, value-amount)
        assert cpu.mem_read(RECORDS, len(records)) == records
        assert cpu.mem_read(actor & 0x1FFFFFFF, len(state)) == state
    assert set(range(ENTRY, ENTRY+108, 4)) <= visited
    print("315 direct cases and 210 caller cases, all 27 instructions reached")
    return factor


HARNESS = r"""
static struct127 actor;
static f32 actual[192], expected[192];
static int run(void) {
    actor.unk1D4 = (struct255 *)actual;
    actor.xz_scale = -1.75f;
    for (int n = -32768; n <= 32767; n++) {
        D_800C3EF0 = n;
        int second = n % 3 == 0 ? -1 : (n & 1 ? 10 : 11);
        for (int j = 0; j < 192; j++) actual[j] = expected[j] = j - 128.5f;
        f32 amount = (f32)n * D_80097D60 * -1.75f;
        expected[173] -= amount;
        if (second != -1) expected[second*16+13] -= amount;
        func_15034EB4((u8 *)&actor, 10, second);
        for (int j = 0; j < 192; j++) if (actual[j] != expected[j]) return 1;
    }
    return 0;
}
"""


def native(tmp, factor):
    source = (GAME / "src/game/generated_61D10.c").read_text()
    start = source.index("void func_15034EB4(")
    body = source[start:source.index("\n}", start)+2]
    header = '#include <ultra64.h>\n#include "structs.h"\ns16 D_800C3EF0;\n'
    header += f"f32 D_80097D60 = {factor.hex()}f;\n"

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("actor->xz_scale", "1.0f"), ("0x34", "0x30"),
                     ("second != -1", "second == 11"), ("-= amount", "+= amount")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("65536 scales per native profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    factor = guest(text, data)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder), factor)
