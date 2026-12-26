"""Check the recovered Init sequence player's remaining spills and buffer transitions."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x10008CE8
NAME = "func_10008CE8"


def images(tmp):
    obj = "build/src/init_8180.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "sequence.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 504 and len(refs) == 26 and refs == bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        offsets = [int(row[2], 0) for row in csv.reader(stream) if row[1] == NAME]
    assert offsets == [0x40, 0xF4, 0x198]
    assert [i for i in range(504) if code[i] != fitted[i]] == [i+3 for i in offsets]
    assert all(code[i+3] == 40 and fitted[i+3] == 52 for i in offsets)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, ENTRY, 504)
    retail = rom[0x8CE8:0x8EE0]
    assert elf[at:at+504] == retail == struct.pack(">126I", *bound_blob(fitted, refs, symbols))
    at = elf_slot_offset(elf, 0x1000D440, 4)
    assert elf[at:at+4] == rom[0xD440:0xD444] == bytes.fromhex("0c00233a")
    return struct.pack(">126I", *bound_blob(code, refs, symbols)), retail, symbols


def simulate(code, symbols, idx, size, reuse, old, fail, busy):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    player = 0x20000 + idx*256
    sequence = 0x8003CA58 + idx*248
    slot = 0x3CA48 + idx*4
    key = 0x3CA3C + idx*2
    initial = 0x40000 if old else 0
    cpu.mem_write(0x3C900 + idx*4, struct.pack(">I", player))
    cpu.mem_write(0x3C916, struct.pack(">H", size))
    cpu.mem_write(0x3CD40, struct.pack(">I", 0x30000))
    cpu.mem_write(0x3001C, struct.pack(">I", 0x123456))
    cpu.mem_write(slot, struct.pack(">I", initial))
    cpu.mem_write(key, struct.pack(">H", 3 if reuse else 2))
    calls = []
    remaining = busy

    def callback(machine, pc, length, name):
        nonlocal remaining
        arity = {"allocate_memory": 4, "func_10004514": 4, "n_alCSeqNew": 2, "func_10018CB0": 2}
        args = tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(arity.get(name, 1)))
        calls.append((name, *args))
        if name == "n_alCSPGetState":
            machine.reg_write(reg.UC_MIPS_REG_V0, int(remaining > 0))
            remaining -= 1
        if name == "allocate_memory":
            assert machine.mem_read(slot, 4) == bytes(4)
            machine.reg_write(reg.UC_MIPS_REG_V0, 0 if fail else 0x50000)
        if name == "func_10004514":
            assert machine.mem_read(key, 2) == bytes([0, 2])
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for name in ("func_10018C60", "n_alCSPGetState", "func_10004074", "allocate_memory",
                 "func_10004514", "n_alCSeqNew", "func_10018CB0", "func_10017B30"):
        cpu.hook_add(UC_HOOK_CODE, callback, name, begin=symbols[name], end=symbols[name])
    cpu.reg_write(reg.UC_MIPS_REG_A0, idx)
    cpu.reg_write(reg.UC_MIPS_REG_A1, 3)
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x70000)
    cpu.reg_write(reg.UC_MIPS_REG_RA, 0x60000)
    cpu.emu_start(ENTRY, 0x60000, count=500)
    expected = [("func_10018C60", player)] + [("n_alCSPGetState", player)]*(busy+1)
    if not reuse:
        if old:
            expected.append(("func_10004074", initial))
        expected.append(("allocate_memory", size, 255, 2, 2))
        if not fail:
            expected.append(("func_10004514", 0x123456, 0x50000, (size+15) & ~15, 1))
    failed = fail and not reuse
    dest = initial if reuse else 0 if failed else 0x50000
    if not failed:
        expected.extend([("n_alCSeqNew", sequence, dest), ("func_10018CB0", player, sequence),
                         ("func_10017B30", player)])
    assert calls == expected
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x60000
    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x70000
    assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (0xFFFFFFFF if failed else 0)
    assert cpu.mem_read(slot, 4) == struct.pack(">I", dest)
    assert cpu.mem_read(key, 2) == bytes([0, 2 if failed else 3])
    return cpu.mem_read(0x3C900, 0x450)


def guest(tmp):
    raw, retail, symbols = images(tmp)
    for case in itertools.product(range(3), (15, 16, 17, 65535), range(2), range(2), range(2), (0, 3)):
        assert simulate(raw, symbols, *case) == simulate(retail, symbols, *case)
    print("192 paired raw and retail cases passed")


DRIVER = r"""
#include <ultra64.h>
#include "macros.h"
static u8 players[3], seq[3], oldBuffer, newBuffer;
static u8 *D_8003C900[3], *D_8003CA48[3], D_8003CA58[3];
static u16 D_8003CA3C[3], D_8003C910[4];
static struct { s32 unused, source; } D_8003CD40[4];
static int index, stops, freed, copies, starts, fail, error, allocations;
static volatile int busy, queries;
static void func_10018C60(u8 *p) { stops++; if (p != &players[index]) error = 1; }
static int n_alCSPGetState(u8 *p) {
    if (p != &players[index]) error = 1;
    return queries++ < busy;
}
static void func_10004074(void *p) { freed++; if (p != &oldBuffer) error = 1; }
static void *allocate_memory(s32 size, s32 tag, s32 pool, s32 flags) {
    if (size != 17 || tag != 255 || pool != 2 || flags != 2 || D_8003CA48[index]) error = 1;
    allocations++;
    return fail ? NULL : &newBuffer;
}
static void func_10004514(s32 src, u8 *p, s32 length, s32 mode) {
    if (src != 456 || p != &newBuffer || length != 32 || mode != 1 ||
        D_8003CA3C[index] != 2) error = 1;
    copies++;
}
static void n_alCSeqNew(u8 *s, u8 *p) {
    if (s != &D_8003CA58[index] || p != D_8003CA48[index]) error = 1;
    seq[index] = 1;
}
static void func_10018CB0(u8 *p, u8 *s) {
    if (p != &players[index] || s != &D_8003CA58[index] || !seq[index]) error = 1;
    seq[index] = 2;
}
static void func_10017B30(u8 *p) {
    if (p != &players[index] || seq[index] != 2) error = 1;
    starts++;
}
@body
static int run(void) {
    int i, reuse, count, failed;
    int limits[] = {0, 1999999, 2000000, 2000001, 4000001, 4000002};
    D_8003CD40[3].source = 456;
    D_8003C910[3] = 17;
    for (i = 0; i < 6; i++) {
        index = i % 3;
        busy = limits[i];
        reuse = i == 1 || i == 3;
        fail = i == 2 || i == 4;
        failed = !reuse && fail;
        D_8003C900[index] = &players[index];
        D_8003CA48[index] = &oldBuffer;
        D_8003CA3C[index] = reuse ? 3 : 2;
        seq[index] = queries = stops = freed = copies = starts = allocations = 0;
        if (func_10008CE8(index, 3) != -failed) return 1;
        count = busy < 4000002 ? busy + 1 : 4000002;
        if (busy == 2000000) count++;
        if (error || queries != count || stops != 1 + (busy >= 2000000)) return 1;
        if (freed != !reuse || allocations != !reuse || copies != (!reuse && !failed)) return 1;
        if (starts != !failed || D_8003CA3C[index] != (failed ? 2 : 3)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    src = (GAME / "src/init_8180.c").read_text()
    start = src.index("s32 " + NAME + "(u8 idx")
    body = src[start:src.index("\n}", start)+2]
    path, exe = tmp / "test.c", tmp / "test"
    for variant in (body, body.replace("polls >= 2000000", "polls > 2000000"),
                    body.replace("ALIGN16(D_8003C910[sequence])", "D_8003C910[sequence]")):
        path.write_text(DRIVER.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("Six native polling cases and two negative controls at O0/O2/O3 passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        native(Path(tmp))
        guest(Path(tmp))
