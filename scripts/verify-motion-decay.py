"""Exercise motion decay through the two adjacent update slots."""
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
TARGETS = {
    "build/src/game/generated_176A00.c.o": [("func_1514A498", 84, 0)],
    "build/src/game/generated_1BA1D0.c.o": [("func_1518F108", 84, 0)],
}
ENTRIES = (0x1514A498, 0x1518F108)
DISPATCH, TABLE, RECORD = 0x1513CFE4, 0x89D60, 0x110000


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    assert cpu.mem_read(TABLE+24, 8) == struct.pack(">II", *ENTRIES)
    visited = set()

    def step(machine, pc, size, unused):
        visited.add(pc)
        if pc in ENTRIES:
            calls.append(pc)
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == RECORD

    cpu.hook_add(UC_HOOK_CODE, step)
    for i, timer, limit, rate, factor in product(
            range(2), (-32768, -1, 0, 1, 32767), (-32768, 0, 1, 32767),
            (-32768, -1, 0, 257, 32767), (-0.5, 0.0, 0.25, 1.0, 1.5)):
        record = bytearray(0x180)
        struct.pack_into(">I", record, 0x10, 1)
        record[0x71] = 6+i
        record[0x5C] = 0xBD
        struct.pack_into(">h", record, 0x1C, timer)
        struct.pack_into(">ff", record, 0x2C, 2.5, -7.75)
        struct.pack_into(">f", record, 0x144+16*i, factor)
        struct.pack_into(">hh", record, 0x156+2*i, limit, rate)
        cpu.mem_write(RECORD, bytes(record))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, RECORD)
        calls = []
        cpu.emu_start(DISPATCH, STOP, count=300)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert calls == [ENTRIES[i]]
        struct.pack_into(">ff", record, 0x2C, 2.5-2.5*factor, -7.75+7.75*factor)
        if timer < limit:
            record[0x5C] = timer*rate & 255
        assert cpu.mem_read(RECORD, len(record)) == record
    for entry in ENTRIES:
        assert set(range(entry, entry+84, 4)) <= visited
    print("1000 dispatcher cases, all 42 callback words reached")


HARNESS = r"""
static int run(void) {
    s32 (*callbacks[])(u8 *) = {func_1514A498, func_1518F108};
    union { f32 aligned; u8 bytes[0x180]; } actual, expected;
    for (int i = 0; i < 2; i++) {
        u8 *a = actual.bytes, *e = expected.bytes;
        for (int n = -32768; n <= 32767; n++) {
            for (unsigned j = 0; j < sizeof(actual); j++) a[j] = j + n;
            s16 rate = (s16)(n * 17 + 11);
            *(s16 *)(a+0x1C) = n;
            *(f32 *)(a+0x2C) = 12.5f;
            *(f32 *)(a+0x30) = -9.0f;
            *(f32 *)(a+0x144+i*16) = 0.25f;
            *(s16 *)(a+0x156+i*2) = 123;
            *(s16 *)(a+0x158+i*2) = rate;
            for (unsigned j = 0; j < sizeof(actual); j++) e[j] = a[j];
            *(f32 *)(e+0x2C) = 9.375f;
            *(f32 *)(e+0x30) = -6.75f;
            if (n < 123) e[0x5C] = n * rate;
            if (callbacks[i](a) != 1) return 1;
            for (unsigned j = 0; j < sizeof(actual); j++) if (a[j] != e[j]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp):
    body = "#include <ultra64.h>\n"
    for obj, targets in TARGETS.items():
        source = (GAME / obj[6:-2]).read_text()
        start = source.index("s32 " + targets[0][0] + "(")
        body += source[start:source.index("\n}", start)+2] + "\n"

    def run(opt, source):
        exe = tmp / "native"
        args = native_command(opt) + ["-fno-strict-aliasing", "-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(source + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("timer <", "timer <="), ("params->rate", "params->limit"),
                     ("0x154", "0x144"), ("0x156", "0x158"), ("return 1;", "return 0;")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("All 65536 timer values per callback and profile, five controls")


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
