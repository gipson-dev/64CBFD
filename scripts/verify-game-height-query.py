"""Verify the signed XZ query wrapper and its three retail call sites."""
import itertools
import re
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_71820.c"
OBJ = "build/" + SOURCE + ".o"
ENTRY = 0x15045714
CONTEXT, QUERY = 0x1510F800, 0x150A6500
CALLS = (0x150457D0, 0x1504627C, 0x15046514)


def verify():
    check_compiler({OBJ: [("func_15045714", 108, 2)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def retail(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return data

    code, refs = payload(GAME / OBJ, "func_15045714")
    words = bound_blob(code, refs, {"func_1510F800": CONTEXT, "func_150A6500": QUERY})
    assert struct.pack(">27I", *words) == retail(ENTRY, 108)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000, 0x20000)
    cpu.mem_write(ENTRY, retail(ENTRY, 108))
    sp, position = 0x28000, 0x11000

    def hook(cpu, pc, size, user):
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        if pc == CONTEXT:
            assert args[0] == 2
            cpu.mem_write(position, struct.pack(">fff", x, 123, z))
        else:
            assert args == [int(x) & 0xFFFFFFFF, int(z) & 0xFFFFFFFF, secondary, selector]
            cpu.mem_write(secondary, struct.pack(">I", 7))
        calls.append(pc)
        for i in range(2, 16):
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xDEAD0000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (CONTEXT, QUERY):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    values = (-32768.0, -7.75, -0.0, 0.5, 32767.75)
    for count, (call, x, z, selector) in enumerate(
            itertools.product(CALLS, values, values, (0, 1, 32768, 65535)), 1):
        calls = []
        secondary = sp + (0x18 if call == CALLS[0] else 0x70)
        start = call if call == CALLS[0] else call - 8
        cpu.mem_write(start, retail(start, call + 8 - start))
        cpu.mem_write(position, bytes(12))
        cpu.mem_write(secondary, bytes(8))
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        for i, arg in enumerate((position, selector, secondary + 4, secondary)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, arg)
        cpu.emu_start(start, call + 8, count=50)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == call + 8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert calls == [CONTEXT, QUERY]
        assert cpu.mem_read(secondary, 8) == struct.pack(">II", 7, 0xDEAD0002)
    print("Guest caller cases", count)


DRIVER = r"""
#include <ultra64.h>
static f32 position[3], x, z;
static s32 phase, secondary, expected;
static void func_1510F800(s32 context) {
    phase = context;
    position[0] = x;
    position[2] = z;
}
static s32 func_150A6500(s32 a, s32 b, s32 *out, s32 selector) {
    if (phase != 2 || a != (s32)x || b != (s32)z || out != &secondary || selector != expected)
        return -1;
    *out = 7;
    return 1234;
}
@body
static int run(void) {
    s32 result;
    for (expected = 0; expected < 65536; expected++) {
        x = (expected - 32768) * 0.75f;
        z = -x;
        position[0] = position[2] = 0;
        phase = secondary = result = 0;
        func_15045714(position, expected, &result, &secondary);
        if (result != 1234 || secondary != 7) return 1;
    }
    return 0;
}
"""


def native(tmp):
    body = re.search(r"^void func_15045714\([^;]*?\) \{.*?^}", (GAME / SOURCE).read_text(), re.M | re.S)[0]
    path, exe = tmp / "height.c", tmp / "height"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in [(body, 0), (body.replace("position[2]", "position[1]"), 1),
                                  (body.replace("func_1510F800(2)", "func_1510F800(3)"), 1)]:
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected
    print("All selectors and two negative controls passed at three optimization levels")


if __name__ == "__main__":
    verify()
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        native(Path(directory))
