"""Check sprite callback 2, both dispatch windows and ordered counter writes."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_HOOK_MEM_WRITE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15168B44"
UNIT = "src/game_1944C0.c"
ENTRY = 0x15168B44
SLOT = 0x8008C9C8 + 2 * 4
WINDOWS = [(0x15167E80, 0x15167EC0, 0x2F), (0x151689D4, 0x15168A04, 0xB2)]


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "counter.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert not refs and not bindings and len(code) == len(fitted) == 104
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        guards = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert [int(r["offset"], 0) // 4 for r in guards] == [
        0, 1, 2, 3, 5, 6, 7, 8, 9, 10, 13, 14, 15, 16, 18]
    patched = bytearray(code)
    for row in guards:
        offset = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, offset, int(row["replacement"], 0))
    assert patched == fitted
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def checked(pc, size):
        pos = elf_slot_offset(elf, pc, size)
        start = pc - (0x7FE5B540 if pc == SLOT else 0x14FD2B50)
        assert elf[pos:pos+size] == rom[start:start+size]
        return elf[pos:pos+size]

    assert checked(ENTRY, 104) == fitted
    slot = checked(SLOT, 4)
    assert slot == struct.pack(">I", ENTRY)
    return code, fitted, slot, [checked(start, end-start) for start, end, _ in WINDOWS]


def guest(code, slot, windows):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15160000, 0x10000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(SLOT & 0x1FFFFFFF, slot)
    record, sp = 0x40000, 0x70000
    writes = []

    def store(machine, access, address, size, value, user):
        writes.append((address - record, size, value & ((1 << (8 * size)) - 1)))

    cpu.hook_add(UC_HOOK_MEM_WRITE, store, begin=record, end=record+183)
    cases = 0
    for (start, end, index), window in zip(WINDOWS, windows):
        cpu.mem_write(start, window)
        cpu.hook_add(UC_HOOK_CODE, lambda m, pc, size, user: m.emu_stop(), begin=end, end=end)
        for high, low, available in itertools.product(
                (0, 1, 2, 29, 30, 127, 128, 254, 255, 256, 32767, 32768, 65535),
                (0, 1, 2, 255, 256, 32767, 32768, 65535),
                (0, 1, 2, 29, 30, 31, 127, 128, 129, 254, 255)):
            data = bytearray([0xA5] * 184)
            data[index], data[63] = 2, available
            struct.pack_into(">HH", data, 20, high, low)
            cpu.mem_write(record, bytes(data))
            cpu.reg_write(reg.UC_MIPS_REG_A0, record)
            cpu.reg_write(reg.UC_MIPS_REG_A3, 1)
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            writes.clear()
            cpu.emu_start(start, end + 4, count=80)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end, (hex(start), hex(cpu.reg_read(reg.UC_MIPS_REG_PC)), writes)
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == record
            if low:
                expected = [(20, 4, high << 16), (56, 2, 30), (20, 4, (high << 16) | (low - 1))]
            elif high < available:
                expected = [(63, 1, available - high), (56, 2, 30)]
            else:
                expected = [(56, 2, 0)]
            assert writes == expected, (high, low, available, writes)
            for offset, size, value in expected:
                data[offset:offset+size] = value.to_bytes(size, "big")
            assert cpu.mem_read(record, 184) == data
            cases += 1
    print(cases, "dispatch and store traces passed", flush=True)


DRIVER = r"""
#include <ultra64.h>
@types
@body
static void (*volatile callback)(SpriteFrameState *) = func_15168B44;
static int run(void) {
    PackedCountState state;
    u32 i, mode;
    if (sizeof(state) != 64 || (u8 *)&state.timer - (u8 *)&state != 56 ||
        (u8 *)&state.packed_count - (u8 *)&state != 20 ||
        (u8 *)&state.available - (u8 *)&state != 63) return 1;
    for (i = 0; i < 65536; ++i) for (mode = 0; mode < 4; ++mode) {
        u32 high = mode == 0 ? 65535 : i;
        u32 low = mode == 0 ? i : 0;
        u32 available = mode <= 1 ? 255 : mode == 2 ? (i & 255) : 0;
        state.packed_count = (high << 16) | low;
        state.timer = -1;
        state.available = available;
        callback((SpriteFrameState *)(void *)&state);
        if ((u32)state.packed_count != ((high << 16) | (low ? low - 1 : 0))) return 2;
        if (state.timer != ((low || high < available) ? 30 : 0)) return 3;
        if (state.available != (!low && high < available ? available - high : available)) return 4;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / UNIT).read_text()
    types = []
    for name in ["SpriteFrameState", "PackedCountState"]:
        end = source.index("} " + name + ";") + len(name) + 3
        types.append(source[source.rindex("typedef struct {", 0, end):end])
    start = source.index("void func_15168B44(")
    body = source[start:source.index("\n}", start)+2]
    path, exe = tmp / "counter.c", tmp / "counter"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, status in [(body, 0), (body.replace("count <", "count <="), 3),
                                (body.replace("0xFFFF) - 1", "0xFFFF) + 1"), 2)]:
            path.write_text(DRIVER.replace("@types", "\n".join(types)).replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == status
        print(opt, "262144 native cases and two controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw, fitted, slot, windows = images(tmp)
        guest(raw, slot, windows)
        guest(fitted, slot, windows)
        native(tmp)
