"""Check the group record activator, including live count and entry changes."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_V0, UC_MIPS_REG_SP, UC_MIPS_REG_PC
from verify_ido_slots import GAME, payload
from tools.tests.test_game_projected_packet_draw import native_command
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_150227BC"
SOURCE = "src/game/generated_49D30.c"


def check_guest(body, caller):
    start, call, lookup = 0x150227BC, 0x1501EB7C, 0x151149AC
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    for base, size in [(start & ~4095, 4096), (call & ~4095, 4096), (lookup & ~4095, 4096),
                       (0xC3000, 4096), (0x200000, 65536), (0x300000, 4096)]:
        cpu.mem_map(base, size)
    cpu.mem_write(start, body)
    cpu.mem_write(call, caller)
    cpu.mem_write(lookup, struct.pack(">II", 0x03E00008, 0))
    records = bytes([0xA5]) * 65536

    def resolve(machine, address, size, data):
        index = machine.reg_read(UC_MIPS_REG_A0)
        seen.append(index)
        machine.reg_write(UC_MIPS_REG_V0, 0x200000 + index * 256)
        if len(seen) == 1:
            machine.mem_write(0xC354A + group, bytes([limit]))
            machine.mem_write(0xC3550 + group * 30 + 1, b"\xff")

    cpu.hook_add(UC_HOOK_CODE, resolve, begin=lookup, end=lookup)
    count = 0
    for group in range(2):
        for initial in range(31):
            for limit in (0, initial, 30):
                row = bytes((group + i * 127) % 256 for i in range(30))
                cpu.mem_write(0xC354A + group, bytes([initial]))
                cpu.mem_write(0xC3550 + group * 30, row)
                cpu.mem_write(0x200000, records)
                cpu.reg_write(UC_MIPS_REG_SP, 0x300800)
                cpu.mem_write(0x300828, struct.pack(">I", group))
                seen = []
                cpu.emu_start(call, call + 8, count=1000)
                assert cpu.reg_read(UC_MIPS_REG_PC) == call + 8
                assert cpu.reg_read(UC_MIPS_REG_SP) == 0x300800
                expected = list(row[:max(1, limit)]) if initial else []
                if len(expected) > 1:
                    expected[1] = 255
                assert seen == expected
                image = bytearray(records)
                for index in expected:
                    image[index * 256 + 0x6E] = 1
                assert cpu.mem_read(0x200000, len(records)) == image
                count += 1
    print(count, "caller and guest cases")


def check_native(tmp):
    source = (GAME / SOURCE).read_text()
    pos = source.index("void func_150227BC(s32 group) {")
    body = source[pos:source.index("\n}", pos) + 2]
    harness = r"""
#include <ultra64.h>
u8 D_800C354A[2], D_800C3550[2][30], records[256][256];
int group, limit, calls, error;
u8 *func_151149AC(u8 id) {
    if (calls >= 30 || id != (calls == 1 ? 255 : (u8)(group + calls * 127))) error = 1;
    if (++calls == 1) {
        D_800C354A[group] = limit;
        D_800C3550[group][1] = 255;
    }
    return records[id];
}
BODY
int run(void) {
    for (group = 0; group < 2; group++) {
        for (int n = 0; n <= 30; n++) {
            for (int mode = 0; mode < 3; mode++) {
                calls = 0;
                D_800C354A[group] = n;
                limit = mode == 0 ? 0 : mode == 1 ? n : 30;
                for (int i = 0; i < 30; i++)
                    D_800C3550[group][i] = group + i * 127;
                func_150227BC(group);
                if (error || calls != (n ? (limit ? limit : 1) : 0)) return 42;
                for (int i = 0; i < calls; i++)
                    if (records[D_800C3550[group][i]][0x6E] != 1) return 42;
                for (int i = 0; i < 256; i++) records[i][0x6E] = 0;
            }
        }
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    __asm__ volatile("int $0x80" : : "a"(1), "b"(run()) : "memory");
}
"""
    exe = tmp / "native"
    for opt, code in [("-O0", body), ("-O2", body), ("-O3", body),
                      ("-O2", body.replace("0x6E", "0x6F")),
                      ("-O2", body.replace("i < *count", "i < 1"))]:
        subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe], cwd=GAME.parent,
                       input=harness.replace("BODY", code), text=True, check=True)
        assert subprocess.run([exe], timeout=10).returncode == (0 if code == body else 42)


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "group.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return struct.unpack(f">{size // 4}I", data)

    words = retail(0x150227BC, 140)
    for label, path in [("raw", raw), ("fitted", GAME / obj)]:
        code, refs = payload(path, NAME)
        assert len(code) == 140 and len(refs) == 5
        assert (code, refs) == payload(raw, NAME)
        linked = tuple(bound_blob(code, refs, symbols))
        assert linked == words
        print(label, len(linked), "words verified")

    check_guest(struct.pack(">35I", *words), struct.pack(">2I", *retail(0x1501EB7C, 8)))
    check_native(tmp)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
