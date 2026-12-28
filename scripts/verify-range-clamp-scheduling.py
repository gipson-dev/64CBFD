"""Check signed endpoint ordering, independent clipping and both caller windows."""
import csv
import itertools
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15143D18"
UNIT = "src/game_16EE20.c"
ENTRY = 0x15143D18
VALUES = (-2147483648, -1, 0, 1, 2, 103, 104, 105, 2147483647)
QUERY, WALK = 0x15143904, 0x151690A4


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "range.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert not refs and not bindings and len(code) == 144 and code == fitted
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert not any(r["function"] == NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    blocks = {}
    for pc, size in [(ENTRY, 144), (QUERY, 0x30), (WALK, 0x34)]:
        start = pc - 0x14FD2B50
        pos = elf_slot_offset(elf, pc, size)
        blocks[pc] = rom[start:start+size]
        assert elf[pos:pos+size] == blocks[pc]
    assert code == blocks[ENTRY]
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    sites = [m.start()+0x14FD2B50 for m in re.finditer(re.escape(call), rom) if m.start()%4 == 0]
    assert sites == [0x15143918, 0x151690BC]
    return blocks


def guest(blocks):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15140000, 0x30000)
    for pc, code in blocks.items():
        cpu.mem_write(pc, code)
    sp, stop = 0x60000, 0x50000
    for pc in (QUERY, WALK):
        end = pc + len(blocks[pc])
        cpu.hook_add(UC_HOOK_CODE, lambda uc, *_: uc.emu_stop(), begin=end, end=end)
    count = 0

    def check(pc, first, last, lower, upper, alias=False):
        nonlocal count
        base = sp + (0x58 if pc == WALK else 0x60)
        lo, hi = sorted((lower, upper))
        left, right = max(min(first, last), lo), min(max(first, last), hi)
        if alias:
            left, right = min(left, hi), last
        cpu.mem_write(base-4, struct.pack(">IiiI", 123, first, last, 456))
        cpu.mem_write(0xD3094, struct.pack(">i", upper))
        args = (first, last, 0, 0) if pc == WALK else (base, base if alias else base+4, lower, upper)
        for index, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + index, value & 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_S0, 111)
        cpu.reg_write(reg.UC_MIPS_REG_S1, 222)
        end = stop if pc == ENTRY else pc + len(blocks[pc])
        cpu.emu_start(pc, stop, count=80)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end, hex(cpu.reg_read(reg.UC_MIPS_REG_PC))
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 111
        assert cpu.reg_read(reg.UC_MIPS_REG_S1) == 222
        assert cpu.mem_read(base-4, 16) == struct.pack(">IiiI", 123, left, right, 456)
        if pc != ENTRY:
            assert cpu.reg_read(reg.UC_MIPS_REG_AT) == int(left < right)
        count += 1

    for a, b, lo, hi in itertools.product(VALUES, repeat=4):
        check(ENTRY, a, b, lo, hi)
    for a, lo, hi in itertools.product(VALUES, repeat=3):
        check(ENTRY, a, a, lo, hi, True)
        check(QUERY, a, lo, 0, hi)
    for a, b in itertools.product(VALUES, repeat=2):
        check(WALK, a, b, 2, 104)
    print(count, "guest cases passed")


DRIVER = r"""
#include <ultra64.h>
@body
static void (*volatile clip)(s32 *, s32 *, s32, s32) = func_15143D18;
static int run(void) {
    static const s32 values[] = {@values};
    unsigned i, j, k, l, n = sizeof(values)/sizeof(values[0]);
    for (i = 0; i < n; i++) for (j = 0; j < n; j++)
    for (k = 0; k < n; k++) for (l = 0; l < n; l++) {
        s32 a = values[i], b = values[j], single = a;
        s32 low = values[k < l ? k : l], high = values[k < l ? l : k];
        s32 first = values[i < j ? i : j], last = values[i < j ? j : i];
        clip(&a, &b, values[k], values[l]);
        if (a != (first < low ? low : first) || b != (last > high ? high : last)) return 1;
        if (i == j) {
            clip(&single, &single, values[k], values[l]);
            if (single != (first < low ? low : first > high ? high : first)) return 2;
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / UNIT).read_text()
    start = source.index("void func_15143D18(s32 *first")
    body = source[start:source.index("\n}", start)+2]
    driver = DRIVER.replace("@values", ", ".join(map(str, VALUES)))
    path, exe = tmp / "range.c", tmp / "range"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, status in [(body, 0), (body.replace("upper < lower", "upper > lower"), 1),
                                (body.replace("upper < *last", "upper > *last"), 1)]:
            path.write_text(driver.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == status
        print(opt, len(VALUES)**4 + len(VALUES)**3, "native cases and two controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        guest(images(tmp))
        native(tmp)
