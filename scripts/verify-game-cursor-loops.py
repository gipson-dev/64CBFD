"""Verify the row-fill and node-cursor loops in their retail caller windows."""
import itertools
import shlex
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_S5, UC_MIPS_REG_SP

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import GameRowDestinationFillTests


def guest(cpu, call):
    cpu.reg_write(UC_MIPS_REG_SP, 0x300800)
    cpu.emu_start(call, call + 8, count=10000)
    assert cpu.reg_read(UC_MIPS_REG_PC) == call + 8
    assert cpu.reg_read(UC_MIPS_REG_SP) == 0x300800


def verify_rows(cpu):
    for row, count, duplicate in itertools.product(range(3), range(31), range(2)):
        cpu.reg_write(UC_MIPS_REG_S5, row)
        cpu.mem_write(0xC363A + row, bytes([count]))
        expected = bytearray([0xA5]) * 4096
        cpu.mem_write(0x200000, bytes(expected))
        pointers = []
        for i in range(30):
            offset = 32 * (0 if duplicate else i) + 4
            pointers.append(0x200000 + offset if i < count else 0)
            if i < count:
                expected[offset:offset + 16] = bytes([255]) * 16
        cpu.mem_write(0xC3960 + 120 * row, struct.pack(">30I", *pointers))
        guest(cpu, 0x1501D9BC)
        assert cpu.mem_read(0x200000, 4096) == expected


def verify_slots(cpu, call):
    node = 0x200000
    for count, mask, link in itertools.product(range(-1, 7), range(64), (0, node, node + 32)):
        cpu.reg_write(UC_MIPS_REG_A0, node)
        cpu.mem_write(0xDD190, struct.pack(">b", count))
        cpu.mem_write(node + 8, struct.pack(">I", link))
        slots = [node if mask & (1 << i) else node + 64 for i in range(6)]
        cpu.mem_write(0xDD198, struct.pack(">6I", *slots))
        guest(cpu, call)
        expected = [link if i < count and ptr == node else ptr for i, ptr in enumerate(slots)]
        assert cpu.mem_read(0xDD198, 24) == struct.pack(">6I", *expected)


def native_slots(tmp):
    source = (GAME / "src/game_1944C0.c").read_text()
    start = source.index("void func_151696DC(void *node) {")
    body = source[start:source.index("\n}", start) + 2]
    harness = r"""
#include <ultra64.h>
s8 D_800DD190;
void *D_800DD198[6];
static void *node[3], *other;
BODY
int run(void) {
    void *links[] = {0, node, &other};
    for (int count = -1; count <= 6; count++) {
        for (int mask = 0; mask < 64; mask++) {
            for (int k = 0; k < 3; k++) {
                D_800DD190 = count;
                node[2] = links[k];
                for (int i = 0; i < 6; i++)
                    D_800DD198[i] = mask & (1 << i) ? (void *)node : &other;
                func_151696DC(node);
                for (int i = 0; i < 6; i++) {
                    void *wanted = (mask & (1 << i)) ? (i < count ? links[k] : (void *)node) : &other;
                    if (D_800DD198[i] != wanted) return 42;
                }
            }
        }
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(run()) : "memory");
}
"""
    exe = tmp / "slots"
    for opt, code in [("-O0", body), ("-O2", body), ("-O3", body),
                      ("-O2", body.replace("node + 8", "node + 4")),
                      ("-O2", body.replace("i < count", "i < count - 1"))]:
        subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe], cwd=GAME.parent,
                       input=harness.replace("BODY", code), text=True, check=True)
        assert subprocess.run([exe], timeout=10).returncode == (0 if code == body else 42)


def verify(tmp):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    for page in (0xC3000, 0xDD000, 0x200000, 0x300000, 0x1501C000, 0x1501D000, 0x15169000):
        cpu.mem_map(page, 4096)

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return data

    targets = [("game/generated_49D30", 0x1501CDC0, 148, [0x1501D9BC]),
               ("game_1944C0", 0x151696DC, 80, [0x15169734, 0x151697A4])]
    for unit, address, size, calls in targets:
        name = f"func_{address:08X}"
        assert name not in (GAME / "retail_word_patches.us.csv").read_text()
        obj = f"build/src/{unit}.c.o"
        plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
        cmd = next(shlex.split(line) for line in plan.splitlines()
                   if "/cc -c " in line and f" -o {obj}.compact " in line)
        raw = tmp / "loop.o"
        subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
        assert (code, refs) == payload(GAME / obj, name)
        assert len(code) == size and len(refs) == 4
        linked = struct.pack(f">{size // 4}I", *bound_blob(code, refs, symbols))
        assert linked == retail(address, size)
        cpu.mem_write(address, linked)
        for call in calls:
            cpu.mem_write(call, retail(call, 8))
            if address == 0x1501CDC0:
                verify_rows(cpu)
            else:
                verify_slots(cpu, call)
        print(name, size // 4, "words verified", len(calls), "caller windows")
    native_slots(tmp)
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(GameRowDestinationFillTests)
    result = unittest.TextTestRunner().run(suite)
    assert result.wasSuccessful() and not result.skipped and result.testsRun == 6


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
