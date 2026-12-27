"""Verify the selected actor state reset against the US image and SDK layout."""
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_WRITE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game_981E0.c"
ENTRY, STOP = 0x150747E4, 0x151FFF00
ACTORS, STRIDE, COUNT = 0xCC2D0, 0x32C, 26


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 92)
    pos = ENTRY - 0x15000000 + 0x2D4B0
    body = elf[off:off+92]
    assert body == rom[pos:pos+92]
    assert rom[0x22B138:0x22B13C] == struct.pack(">I", ENTRY)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, body)
    cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
    writes = []

    def watch(cpu, access, address, size, value, data):
        writes.append((address & 0x1FFFFFFF, size, value & ((1 << (8*size))-1)))

    cpu.hook_add(UC_HOOK_MEM_WRITE, watch)
    count = 0
    for slot in range(COUNT + 1):
        selected = ACTORS + (slot-1)*STRIDE
        for active in (ACTORS, ACTORS + (COUNT-1)*STRIDE, selected if slot else 0x120000):
            for value in (0, 1, 0x1234567F, 0x80000080, 0xFFFFFFFE, 0xFFFFFFFF):
                cpu.mem_write(ACTORS, b"X" * (COUNT*STRIDE))
                cpu.mem_write(0xD154C, struct.pack(">I", active | 0x80000000))
                cpu.mem_write(active+0x65, bytes([slot]))
                cpu.mem_write(0xD1580, struct.pack(">I", value))
                writes.clear()
                cpu.emu_start(ENTRY, STOP, count=30)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
                expected = [(selected+0x218, 4, 0), (selected+0x232, 1, value & 255)]
                assert writes == (expected if slot else [])
                count += 1
    print(count, "MIPS cases with ordered writes")


def native():
    src = (GAME / OWNER).read_text()
    start = src.index("void func_150747E4(")
    body = src[start:src.index("\n}", start)+2]
    code = r"""
#include <ultra64.h>
#include "structs.h"
_Static_assert(sizeof(struct127) == 0x32C, "actor stride");
_Static_assert(__builtin_offsetof(struct127, unk65) == 0x65, "selection");
_Static_assert(__builtin_offsetof(struct127, unk218) == 0x218, "pointer");
_Static_assert(__builtin_offsetof(struct127, unk232) == 0x232, "state");
static struct127 D_800CC2D0[26];
static struct127 *D_800D154C;
static s32 D_800D1580;
static struct216 marker;
""" + body + r"""
static int run(void) {
    for (int slot = 0; slot <= 26; slot++) {
        D_800D154C = &D_800CC2D0[slot ? slot-1 : 0];
        D_800D154C->unk65 = slot;
        for (int value = 0; value <= 255; value++) {
            D_800D1580 = 0xA5AA5500U | value;
            for (int i = 0; i < 26; i++) {
                D_800CC2D0[i].unk218 = &marker;
                D_800CC2D0[i].unk232 = 0x55;
            }
            func_150747E4();
            for (int i = 0; i < 26; i++) {
                int hit = i+1 == slot;
                if (D_800CC2D0[i].unk218 != (hit ? NULL : &marker) ||
                    D_800CC2D0[i].unk232 != (hit ? value : 0x55)) return 1;
            }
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
        for old, new in [("slot != 0", "slot > 1"), ("D_800D1580;", "D_800D1580 >> 8;"),
                         ("actor->unk218 = NULL;", "")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("6912 native cases per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_150747E4", 92, 6)]})
    guest()
    native()
