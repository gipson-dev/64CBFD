"""Verify the current player sequence cursor and the animation caller's branch."""
import itertools
import re
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_AC030.c"
ENTRY, CALL, CONTINUE = 0x1507F454, 0x1507F9D8, 0x1507FABC


def guest():
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x100000)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for addr, size in ((ENTRY, 108), (CALL, 32)):
        pos = elf_slot_offset(elf, addr, size)
        offset = addr - 0x15000000 + 0x2D4B0
        code = rom[offset:offset+size]
        assert code == elf[pos:pos+size]
        cpu.mem_write(addr, code)

    def pointer(addr, target):
        cpu.mem_write(addr, struct.pack(">I", target))

    visited = set()

    def observe(machine, pc, size, user):
        if ENTRY <= pc < ENTRY+108:
            visited.add(pc)
        if pc in (CALL+32, CONTINUE):
            machine.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, observe)
    pointer(0xD154C, 0x100000)
    pointer(0x10031C, 0x110000)
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x140000)
    count = 0
    for sequence, cursor, value in itertools.product((0, 1, 2, 127, 128, 255), range(256), (0, 1, 255)):
        index = (cursor+1) & 255
        pointer(0x86BA0 + 4*sequence, 0x120000 + 256*sequence)
        row = bytearray([0 if value else 1] * 256)
        row[index] = value
        cpu.mem_write(0x120000 + 256*sequence, bytes(row))
        before = bytes((0xAA, sequence, cursor, 0x55))
        cpu.mem_write(0x11005B, before)
        cpu.reg_write(reg.UC_MIPS_REG_T2, 0x110058)
        cpu.emu_start(CALL, 0, count=50)
        done = sequence == 0 or value == 0
        expected = before if sequence == 0 else bytes((0xAA, 0 if done else sequence, 0 if done else index, 0x55))
        assert cpu.mem_read(0x11005B, 4) == expected
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == int(done)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == (CALL+32 if done else CONTINUE)
        assert cpu.reg_read(reg.UC_MIPS_REG_T2) == 0x110058
        count += 1
    assert len(visited) == 27
    print(count, "guest caller cases, all 27 words")


DRIVER = r"""
#include <ultra64.h>
#include "cbfd_function_names.h"
static struct { u8 pad[0x31C]; u8 *extra; } player;
static u8 *D_800D154C = (u8 *)&player;
static u8 *D_80086BA0[256], row[256], extra[0x60];
@body
static int run(void) {
    player.extra = extra;
    for (int s = 0; s < 256; s++) {
        D_80086BA0[s] = row;
        for (int i = 0; i < 256; i++) {
            int next = (i + 1) & 255;
            for (int live = 0; live < 2; live++) {
                extra[0x5C] = s;
                extra[0x5D] = i;
                row[i] = !live;
                row[next] = live ? 255 : 0;
                if (advancePlayerSequence() != (!s || !live)) return 1;
                if (extra[0x5C] != (live ? s : 0)) return 2;
                if (extra[0x5D] != (!s ? i : live ? next : 0)) return 3;
            }
        }
        D_80086BA0[s] = 0;
    }
    return 0;
}
"""


def native(tmp):
    body = re.search(r"^s32 func_1507F454\(void\) \{.*?^}", (GAME / SOURCE).read_text(), re.M | re.S)[0]
    path, exe = tmp / "sequence.c", tmp / "sequence"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in ((body, 0), (body.replace("state[5]++;", ""), 1),
                                  (body.replace("state[4] = 0;", ""), 2)):
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected
    print("131072 native cases and two negative controls per profile")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler({"build/" + SOURCE + ".o": [("func_1507F454", 108, 4)]})
    guest()
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        native(Path(directory))
