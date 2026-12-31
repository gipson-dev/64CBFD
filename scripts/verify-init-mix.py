"""Check Init channel priority, mix masks and the two byte-index guards."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1000D758
NAME = "func_1000D758"
SOURCE = "src/init_B1B0.c"
OBJECT = "build/src/init_B1B0.c.o"
MIX, MODE, TIMER, UPDATE = 0x1000CBF0, 0x151F2CDC, 0x1000CEAC, 0x1000D2F8


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    preprocess, = [line.split(" > ")[0] for line in plan if line.endswith("> build/src/init_B1B0.c")]
    cmd, = [shlex.split(line) for line in plan if "/cc -c " in line and " -o " + OBJECT + ".compact " in line]
    src, obj = tmp / "mix.c", tmp / "mix.o"
    src.write_bytes(subprocess.check_output(shlex.split(preprocess), cwd=GAME))
    subprocess.run(cmd[:-2] + [obj, src], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert refs == bindings and len(refs) == 17 and len(raw) == len(fitted) == 532
    diff = [i for i in range(0, 532, 4) if raw[i:i+4] != fitted[i:i+4]]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert diff == [int(r["offset"], 0) for r in rows] == [476, 504]
    for i, row in zip(diff, rows):
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0] == 0x320400FF
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0] == 0x02002025
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert syms[NAME] == ENTRY
    pos = elf_slot_offset(elf, ENTRY, 532)
    retail = (GAME / "conker.us.bin").read_bytes()[0xD758:0xD96C]
    def bind(data):
        return struct.pack(">133I", *bound_blob(data, refs, syms, elf_order=True))
    assert bind(fitted) == elf[pos:pos+532] == retail
    return bind(raw), retail


def cases():
    for types in product((-2, -1, 0, 1, 2, 3, 4, 5, 0x41, 0x45, 0xF5, 0x105), repeat=3):
        yield (*types, 1, 0, 0)
    for mode, level, gate in product((0, 1, 2), (124, 125, 128, 129, 367, 368, 369, 370, 456, 457, 65535), (0, 1)):
        yield (1, 2, 0x41, mode, level, gate)


def expected(row):
    a, b, c, mode, level, gate = row
    if gate:
        return []
    groups = [0] * 6
    flags = 0
    for i, value in enumerate((a, b, c)):
        if value < 0:
            continue
        if value & 64:
            flags |= 1 << i
        kind = value & ~240
        if kind < 6:
            groups[kind] |= 1 << i
    high, middle = groups[5], groups[3] | groups[4]
    if high:
        calls = [(MIX, 6000, 1024, 255 ^ high ^ flags), (MIX, 32768, 25600, high)]
    elif middle:
        calls = [(MIX, 500, 1024, 255 ^ middle), (MIX, 32768, 2048, middle)]
    else:
        calls = [(MODE,)]
        if mode == 1 and level < 457 and level not in (125, 126, 127, 128, 368, 369):
            calls.append((MIX, 14000, 512, 255 ^ (groups[1] | groups[2])))
        else:
            calls.append((MIX, 32768, 2048, 255))
    return calls + [(TIMER, i) for i in range(3)] + [(UPDATE, i, 0x3F800000, 0xC0000000, 37) for i in range(3)]


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_map(0x151F0000, 0x10000)
    cpu.mem_write(ENTRY, code)
    stop = 0x1001F000
    def hook(u, pc, size, count):
        calls.append((pc, *(u.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(count))))
        u.reg_write(reg.UC_MIPS_REG_V0, row[3])
        u.reg_write(reg.UC_MIPS_REG_PC, u.reg_read(reg.UC_MIPS_REG_RA))
    for pc, count in ((MIX, 3), (MODE, 0), (TIMER, 1), (UPDATE, 4)):
        cpu.hook_add(UC_HOOK_CODE, hook, count, pc, pc)
    for row in cases():
        calls = []
        cpu.mem_write(0x41F00, bytes([row[5]]))
        cpu.mem_write(0x427F4, struct.pack(">H", row[4]))
        for i, kind in enumerate(row[:3]):
            slot = 0x60000 + 256*i
            cpu.mem_write(0x417B0 + 4*i, struct.pack(">I", 0 if kind == -2 else slot))
            cpu.mem_write(slot+4, struct.pack(">I", 0 if kind < 0 else i+1))
            cpu.mem_write(0x2B078 + 16*(i+1), struct.pack(">I", max(0, kind)))
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x90000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_F12, 0x3F800000)
        cpu.reg_write(reg.UC_MIPS_REG_F14, 0xC0000000)
        cpu.reg_write(reg.UC_MIPS_REG_A2, 37)
        cpu.emu_start(ENTRY, stop, count=500)
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x90000 and calls == expected(row), (row, calls)


HARNESS = r"""
#include <ultra64.h>
#include "functions.h"
#include "variables.h"

struct138 D_8002B074[4];
struct151 *D_800417B0[3];
u8 D_80041F00;
s16 D_800427F4;
static struct151 channels[3];
static int mode, failed;
static const u32 *cursor;
static void check(u32 word) {
    if (word != *cursor++) failed = 1;
}
void func_1000CBF0(s32 a, s32 b, s32 c) {
    check(0x1000CBF0); check(a); check(b); check(c);
}
s32 func_151F2CDC(void) { check(0x151F2CDC); return mode; }
void func_1000CEAC(s32 i) { check(0x1000CEAC); check(i); }
void func_1000D2F8(u8 i, f32 x, f32 y, s32 bits) {
    check(0x1000D2F8); check(i);
    check(x == 1.0f ? 0x3f800000 : 0);
    check(y == -2.0f ? 0xc0000000 : 0);
    check(bits);
}
"""

DRIVER = r"""
static int run(void) {
    for (unsigned n = 0; n < sizeof(rows)/sizeof(rows[0]); ++n) {
        const u32 *row = rows[n];
        for (int i = 0; i < 3; i++) {
            s32 value = row[i];
            D_800417B0[i] = value == -2 ? 0 : &channels[i];
            channels[i].unk4 = value < 0 ? 0 : i + 1;
            __builtin_memcpy((u8 *)&D_8002B074[i+1] + 4, &value, 4);
        }
        mode = row[3];
        D_800427F4 = row[4];
        D_80041F00 = row[5];
        cursor = row + 6;
        func_1000D758(1.0f, -2.0f, 37);
        if (failed || *cursor != 0xffffffff) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("void func_1000D758(f32")
    body = text[start:text.index("\n}", start)+2]
    rows = []
    for row in cases():
        fields = [*row, *(w for call in expected(row) for w in call), 0xffffffff]
        rows.append("{" + ",".join(map(str, fields)) + "}")
    tables = "\nstatic const u32 rows[][40] = {\n" + ",\n".join(rows) + "\n};\n"
    src, exe = tmp / "host.c", tmp / "host"
    for opt in ("-O0", "-O2", "-O3"):
        changes = [("", "")]
        if opt == "-O2":
            changes.extend([("rawType & 0x40", "rawType & 0x20"), ("5 == type", "6 == type"),
                            ("level < 0x7D", "level <= 0x7D")])
        for old, new in changes:
            assert old in body
            src.write_text(HARNESS + body.replace(old, new) + tables + DRIVER + START)
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", "-mstackrealign", src, "-o", exe],
                           cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("Native -O0, -O2, -O3 and three negative controls passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as folder:
        tmp = Path(folder)
        native(tmp)
        for code in images(tmp):
            guest(code)
        print("133 linked words, two guards and", len(list(cases())), "cases per stream passed")
