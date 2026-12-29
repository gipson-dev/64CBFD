"""Verify released-resource list splicing against the US caller and SDK32."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_1000A348"
UNIT = "src/init_8F90.c"
ENTRY = 0x1000A348
CALLER = 0x1000A30C
BASE = 0x800406A0


def cases():
    for size in range(5):
        for states in product(range(4), repeat=size):
            for free in range(4):
                active = [i for i, state in enumerate(states) if state]
                reusable = list(range(size, size+free))
                for i, state in enumerate(states):
                    if not state:
                        reusable.insert(min(1, len(reusable)), i)
                yield states, free, active, reusable


def fixture(states, free, active, reusable, recycle):
    data = bytearray([0xAD]) * 0x300
    size = len(states)

    def word(at, value):
        struct.pack_into(">I", data, at, value)

    def address(i):
        return BASE + 0x40 + 32*i

    def chain(offset, nodes):
        word(offset, address(nodes[0]) if nodes else 0)
        for j, i in enumerate(nodes):
            word(0x40+32*i, address(nodes[j+1]) if j+1 < len(nodes) else 0)
            word(0x44+32*i, address(nodes[j-1]) if j else 0)

    chain(4, active if recycle else list(range(size)))
    chain(16, reusable if recycle else list(range(size, size+free)))
    for i, state in enumerate(states):
        at = 0x40 + 32*i
        released = recycle and not state
        word(at+8, 0xF1230000+i)
        word(at+12, 0 if released else BASE+0x200+4*i)
        data[at+20] = 0x80 if state & 1 else 0
        data[at+22] = 0xFF if state & 2 else 0
        if released:
            word(0x200+4*i, 0xF1230000+i)
    return bytes(data)


def guest(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "recycle.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 204 and refs == bindings and len(refs) == 2
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert [int(row["offset"], 0) for row in rows] == [0x8C, 0x90, 0x94, 0x98, 0x9C, 0xA0, 0xA4, 0xAC]
    patched = bytearray(code)
    for row in rows:
        at = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, at)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, at, int(row["replacement"], 0))
    assert patched == fitted
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    at = elf_slot_offset(elf, CALLER, 0x114)
    assert elf[at:at+0x114] == rom[0xA30C:0xA420]
    assert [i*4 for i, (w,) in enumerate(struct.iter_unpack(">I", rom)) if w == 0x0C0028D2] == [0xA320]
    for body in (code, fitted):
        linked = struct.pack(">51I", *bound_blob(body, refs, elf_order=True))
        if body == fitted:
            assert linked == rom[0xA348:0xA414]
        cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
        cpu.mem_map(0, 0x100000)
        cpu.mem_map(ENTRY & ~4095, 4096)
        cpu.mem_write(CALLER, rom[0xA30C:0xA348]+linked)
        for case in cases():
            initial = fixture(*case, False)
            expected = fixture(*case, True)
            for flag in (0, 1, 0xFFFFFFFF):
                cpu.mem_write(BASE & 0x1FFFFFFF, initial)
                cpu.mem_write(0x3E384, struct.pack(">I", flag))
                cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80000)
                cpu.mem_write(0x80024, struct.pack(">I", 0x90000))
                cpu.emu_start(CALLER, 0x90000, count=500)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x90000
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80078
                assert cpu.mem_read(0x3E384, 4) == bytes(4)
                assert cpu.mem_read(BASE & 0x1FFFFFFF, len(initial)) == (expected if flag else initial), case
    print(3*len(list(cases())), "caller cases per MIPS body")


def native(tmp):
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(void) {")
    body = source[start:source.index("\n}", start)+2]
    rows = []
    for states, free, active, reusable in cases():
        def array(items):
            return "{" + ",".join(map(str, items or [0])) + "}"
        rows.append("{%d,%d,%d,%d,%s,%s,%s}" % (
            len(states), free, len(active), len(reusable), array(states), array(active), array(reusable)))
    driver = """
#include <ultra64.h>
#include "variables.h"
#include "cbfd_function_names.h"
struct147 D_800406A0;
@body
static struct54 nodes[7];
static u32 output[4];
static struct { int n, f, a, r, state[4], active[4], reuse[7]; } tests[] = { @rows };
static int check(struct54 *node, int n, int *order) {
    struct54 *previous = 0;
    for (int i=0; i<n; i++) {
        if (node != nodes+order[i] || node->unk4 != previous) return 1;
        previous = node;
        node = node->unk0;
    }
    return node != 0;
}
static int run(void) {
    for (unsigned t=0; t<sizeof(tests)/sizeof(tests[0]); t++) {
        int n=tests[t].n, f=tests[t].f;
        D_800406A0.unk4 = n ? (s32)nodes : 0;
        D_800406A0.unk10 = f ? nodes+n : 0;
        for (int i=0; i<n+f; i++) {
            nodes[i].unk0 = i+1==n || i+1==n+f ? 0 : nodes+i+1;
            nodes[i].unk4 = i==0 || i==n ? 0 : nodes+i-1;
            if (i<n) {
                output[i] = 0;
                nodes[i].unk8 = 0xF1230000U+i;
                nodes[i].unkC = (s32)&output[i];
                nodes[i].unk14 = tests[t].state[i]&1 ? -128 : 0;
                nodes[i].unk16 = tests[t].state[i]&2 ? 255 : 0;
            }
        }
        recycleReleasedResourceNodes();
        if (check((struct54 *)D_800406A0.unk4, tests[t].a, tests[t].active) ||
            check(D_800406A0.unk10, tests[t].r, tests[t].reuse)) return 1;
        for (int i=0; i<n; i++) {
            int keep = tests[t].state[i];
            if (output[i] != (keep ? 0 : 0xF1230000U+i) ||
                nodes[i].unkC != (keep ? (s32)&output[i] : 0)) return 1;
        }
    }
    return 0;
}
""".replace("@rows", ",\n".join(rows))
    controls = [body.replace("&&", "||"), body.replace("successor->unk4 = current;", ""),
                body.replace("*release = current->unk8;", "*release = 0;")]
    assert len(set([body, *controls])) == 4
    path, exe = tmp / "test.c", tmp / "test"
    for variant in (body, *controls):
        path.write_text(driver.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print(len(rows), "cases and three controls per native profile")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        guest(Path(directory))
        native(Path(directory))
