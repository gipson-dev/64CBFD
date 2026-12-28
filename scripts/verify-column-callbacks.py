"""Check the column callback scan through its caller and registered counter update."""
import csv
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15167010"
UNIT = "src/game_1944C0.c"
ENTRY = 0x15167010
CALLER, STOP = 0x1501941C, 0x15019434
UPDATE = 0x1516D400
TABLE = 0x8008B4A8


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "columns.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 92 and code == fitted and refs == bindings
    assert refs == {20: [("R_MIPS_HI16", "D_8008B4A8")], 24: [("R_MIPS_LO16", "D_8008B4A8")]}
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert not any(r["function"] == NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: sym[1] for _, name, sym, _ in symbol_rows(elf)}
    assert symbols["D_8008B4A8"] == TABLE
    blocks = {}
    for pc, size in [(ENTRY, 92), (CALLER, STOP-CALLER), (UPDATE, 232), (TABLE, 103*52)]:
        start = 0x22FF68 if pc == TABLE else pc - 0x14FD2B50
        pos = elf_slot_offset(elf, pc, size)
        blocks[pc] = rom[start:start+size]
        assert elf[pos:pos+size] == blocks[pc]
    assert struct.pack(">23I", *bound_blob(code, refs, symbols, elf_order=True)) == blocks[ENTRY]
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    assert [m.start() for m in re.finditer(re.escape(call), rom) if m.start()%4 == 0] == [0x468DC]
    return blocks


def guest(blocks):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x200000)
    for pc, code in blocks.items():
        cpu.mem_write(pc & 0x1FFFFFFF, code)
    table = blocks[TABLE]
    registered = {i: struct.unpack_from(">I", table, 52*i+24)[0] for i in range(103)}
    assert {i: p for i, p in registered.items() if p} == {17: UPDATE, 102: UPDATE}
    visits, calls = [], []

    def visit(uc, pc, size, user):
        visits.append(uc.reg_read(reg.UC_MIPS_REG_S0))

    # The backedge preloads the next callback in its delay slot. Both paths test it here.
    cpu.hook_add(UC_HOOK_CODE, visit, begin=ENTRY+36, end=ENTRY+36)
    cpu.hook_add(UC_HOOK_CODE, lambda uc, *_: calls.append(uc.reg_read(reg.UC_MIPS_REG_S0)),
                 begin=UPDATE, end=UPDATE)
    cpu.hook_add(UC_HOOK_CODE, lambda uc, *_: uc.emu_stop(), begin=STOP, end=STOP)
    count = 0
    for slot in [None, *range(103)]:
        data = bytearray(table)
        if slot is not None:
            for i in registered:
                struct.pack_into(">I", data, i*52+24, UPDATE if i == slot else 0)
        cpu.mem_write(TABLE & 0x1FFFFFFF, bytes(data))
        for disabled in (0, 1):
            for step in (0, 1, 17, 255):
                initial = (0, 238, 254, 255)
                visits.clear()
                calls.clear()
                cpu.mem_write(0xBEAC0, bytes([disabled]))
                cpu.mem_write(0xBE9A0, bytes([step]))
                cpu.mem_write(0xDD2A0, bytes(initial))
                saved = {reg.UC_MIPS_REG_SP: 0x70000, reg.UC_MIPS_REG_S0: 1,
                         reg.UC_MIPS_REG_S1: 2, reg.UC_MIPS_REG_S2: 3}
                for r, value in saved.items():
                    cpu.reg_write(r, value)
                cpu.emu_start(CALLER, STOP+4, count=1600)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
                assert all(cpu.reg_read(r) == value for r, value in saved.items())
                assert visits == ([] if disabled else [TABLE+52*i for i in range(101)])
                target = 17 if slot is None else slot
                expected = [] if disabled or target >= 101 else [TABLE+target*52]
                assert calls == expected
                assert cpu.mem_read(0xDD2A0, 4) == bytes(
                    min(255, x+step) if expected else x for x in initial)
                count += 1
    print(count, "guest cases passed")


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
struct115 D_8008B4A8[103];
@body
static unsigned calls;
static void countCallback(void) { calls++; }
static void (*volatile scan)(void) = func_15167010;
static int run(void) {
    int i;
    if (sizeof(struct115) != 52 || __builtin_offsetof(struct115, unk18) != 24) return 1;
    for (i = 0; i < 103; i++) {
        calls = 0;
        D_8008B4A8[i].unk18 = (void (*)(struct102 *))countCallback;
        scan();
        if (calls != (unsigned)(i < 101)) return 2;
        D_8008B4A8[i].unk18 = NULL;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / UNIT).read_text()
    start = source.index("void func_15167010(void) {")
    body = source[start:source.index("\n}", start)+2]
    path, exe = tmp / "columns.c", tmp / "columns"
    for opt in ("-O0", "-O2", "-O3"):
        for limit, status in [(101, 0), (100, 2), (102, 2)]:
            variant = body.replace("columnCount = 101", f"columnCount = {limit}")
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == status
        print(opt, "103 native slots and both boundary controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        guest(images(tmp))
        native(tmp)
