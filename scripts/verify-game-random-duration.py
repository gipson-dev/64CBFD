"""Check the random duration selector and the retail timer comparison."""
import itertools
import re
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_AC030.c"
OBJ = "build/" + SOURCE + ".o"
ENTRY, CALL, RNG = 0x1507F4C0, 0x1507F164, 0x150ADA20


def verify():
    check_compiler({OBJ: [("func_1507F4C0", 140, 3)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}

    def retail(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return data

    code, refs = payload(GAME / OBJ, "func_1507F4C0")
    assert struct.pack(">35I", *bound_blob(code, refs, symbols)) == retail(ENTRY, 140)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000, 0x20000)
    cpu.mem_map(0xBE000, 0x1000)
    cpu.mem_write(ENTRY, retail(ENTRY, 140))
    cpu.mem_write(CALL, retail(CALL, 36))
    cpu.mem_write(RNG, struct.pack(">II", 0x03E00008, 0))
    reached = set()

    def observe(machine, pc, size, user):
        nonlocal calls
        if ENTRY <= pc < ENTRY + 140:
            reached.add(pc)
        if pc == RNG:
            calls += 1
            assert machine.reg_read(reg.UC_MIPS_REG_SP) == stack - 40
            for n in range(2, 16):
                machine.reg_write(reg.UC_MIPS_REG_0 + n, 0xBAD00000 + n)
            machine.reg_write(reg.UC_MIPS_REG_V0, draw)
        if pc in (CALL + 36, 0x1507F388):
            machine.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, observe)
    total = 0
    for mode, scene, draw in itertools.product(
            (0, 1, 2, 127, 255), (0, 0x30, 0x31, 0x32),
            (0, 1, 29, 30, 59, 60, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF)):
        skip = mode != 0 and scene == 0x31
        threshold = 0 if skip else (180, 60, 0)[min(mode, 2)] + draw % (60 if mode < 2 else 30)
        for timer in sorted({0, max(0, threshold-1), threshold, threshold+1, 65535}):
            stack = 0x20000 + 8 * (total & 1)
            calls = 0
            cpu.mem_write(stack + 0x94, struct.pack(">I", 0x18000))
            cpu.mem_write(0x18002, struct.pack(">H", timer))
            cpu.mem_write(0x1800C, bytes([mode]))
            cpu.mem_write(0xBE9F0, struct.pack(">I", scene))
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_T4, 0x18000)
            cpu.emu_start(CALL, 0, count=80)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == (0x1507F388 if timer < threshold else CALL+36)
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == threshold and calls == int(not skip)
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            total += 1
    print(total, "caller cases,", len(reached), "words executed")
    assert set(range(ENTRY, ENTRY+140, 4)) - reached == {ENTRY+0x34, ENTRY+0x78}  # Redundant immediate load and zero-divisor trap are unreachable.


DRIVER = r"""
#include <ultra64.h>
s32 D_800BE9F0;
static u32 sample, calls;
s32 func_150ADA20(void) { calls++; return (s32)sample; }
@body
static int run(void) {
    int mode, i, skip, expected;
    for (mode = -1; mode <= 256; mode++)
        for (D_800BE9F0 = 48; D_800BE9F0 <= 50; D_800BE9F0++)
            for (i = 0; i < 120; i++) {
                sample = i < 60 ? (u32)i : 0xffffffffU - (i - 60);
                calls = 0;
                skip = mode && D_800BE9F0 == 49;
                expected = skip ? 0 : mode == 0 ? 180 + sample % 60 :
                           mode == 1 ? 60 + sample % 60 : sample % 30;
                if (func_1507F4C0(mode) != expected || calls != !skip) return 1;
            }
    return 0;
}
"""


def native(tmp):
    body = re.search(r"^s32 func_1507F4C0\([^;]*?\) \{.*?^}", (GAME / SOURCE).read_text(), re.M | re.S)[0]
    path, exe = tmp / "duration.c", tmp / "duration"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in [(body, 0), (body.replace("span = 30", "span = 31"), 1),
                                  (body.replace("return 0;", "return func_150ADA20();"), 1)]:
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected
    print("92,880 cases and two negative controls passed per optimization level")


if __name__ == "__main__":
    verify()
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        native(Path(directory))
