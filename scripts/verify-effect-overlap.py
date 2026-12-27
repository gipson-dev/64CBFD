"""Verify both the unpatched overlap scanner and the installed retail code."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_effect_overlap_scanner_match as oracle
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_151555AC"
ENTRY = 0x151555AC


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and line.endswith(" " + SOURCE)]
    obj = tmp / "raw.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(raw) == len(fitted) == 384 and len(refs) == len(bindings) == 6
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdffb8")
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert len(guards) == 24
    expected = {}
    for off in range(0, 384, 4):
        before, after = raw[off:off+4], fitted[off:off+4]
        if before != after or refs.get(off) != bindings.get(off):
            expected[off] = (before, after, refs.get(off), bindings.get(off))
    assert len(expected) == len(guards)
    for row in guards:
        off = int(row["offset"], 0)
        before, after, old, new = expected.pop(off)
        for key, word, links in [("expected", before, old), ("replacement", after, new)]:
            assert int(row[key], 0) == int.from_bytes(word, "big")
            assert row[key+"_relocations"] == (":".join(links[0]) if links else "-")
        assert not row["insert_after"] and row["omit"] == "false"
    assert not expected
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    assert symbols["D_800DCE50"] + 0x340 == symbols["D_800DD190"] == oracle.TABLE + 0x340
    assert symbols["D_800A6030"] == oracle.COLUMNS
    # IDO emits separate HI/LO pairs for the table and its exclusive end.
    assert refs[60] == refs[64] == [("R_MIPS_LO16", "D_800DCE50")]
    assert raw[62:64] == b"\x03\x40" and raw[66:68] == b"\0\0"
    candidate = bound_blob(raw, refs, symbols, elf_order=True)
    retail = bound_blob(fitted, bindings, symbols, elf_order=True)
    start = elf_slot_offset(elf, ENTRY, 384)
    assert struct.pack(">96I", *retail) == elf[start:start+384] == rom[0x182A5C:0x182BDC]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    assert [i for i in range(0, len(rom)-3, 4) if struct.unpack_from(">I", rom, i)[0] == jal] == [0x182974]
    return candidate, retail


def guest(words):
    seen = set()
    count = 0
    for case in oracle.cases():
        initial = oracle.fixture(case)
        memory, result = oracle.reference(initial, case)
        machine = oracle.OverlapOracle(words, initial, case)
        saved = machine.r[16:24] + machine.r[28:32]
        machine.run()
        assert oracle.public(machine.memory) == oracle.public(memory) and machine.r[2] == result, case
        assert machine.r[16:24] + machine.r[28:32] == saved and not machine.calls
        seen.update(machine.visits)
        count += 1
    assert count == 323 and len(seen) >= 94
    print(count, "guest cases passed,", len(seen), "words visited")


HARNESS = """
EffectOverlapColumns151555AC D_800A6030;
static EffectRow151555AC table[2];
#define D_800DCE50 table
static EffectOverlapNode151555AC head, tail;
typedef char CheckLayout[(sizeof(table)==0x340 &&
    __builtin_offsetof(EffectOverlapNode151555AC, next)==8 &&
    __builtin_offsetof(EffectOverlapNode151555AC, x)==16 &&
    __builtin_offsetof(EffectOverlapNode151555AC, extent)==24 &&
    __builtin_offsetof(EffectOverlapNode151555AC, tag)==42) ? 1 : -1];
"""

RUN = """
static int run(void) {
    f32 center[2] = {10, 20}, extent[2] = {2, 3};
    s32 tags[4] = {11, 22, 33, 44};
    int i, j, k, x, y;
    D_800A6030.index[0] = 3;
    D_800A6030.index[1] = 7;
    if (func_151555AC(center, extent, tags, 4)) return 1;
    head.next = &tail;
    tail.extent[0] = tail.extent[1] = 1;
    for (i=0; i<2; i++) for (j=0; j<2; j++) {
        table[i][j ? 7 : 3] = &head;
        for (k=0; k<4; k++) {
            tail.tag = tags[k];
            for (x=-4; x<=4; x++) for (y=-5; y<=5; y++) {
                tail.x = 10+x;
                tail.y = 20+y;
                if (func_151555AC(center, extent, tags, k+1) !=
                    (x>=-3 && x<=3 && y>=-4 && y<=4)) return 1;
                if (func_151555AC(center, extent, tags, k)) return 1;
            }
        }
        table[i][j ? 7 : 3] = 0;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    end = text.index("typedef EffectOverlapNode151555AC *EffectRow151555AC[104];")
    types = text[text.rindex("typedef struct {", 0, end):text.index("\n", end)]
    start = text.index("s32 func_151555AC(f32 *center")
    body = text[start:text.index("\n}", start)+2]
    path, exe = tmp/"test.c", tmp/"test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("row < 2", "row < 1"), ("column < 2", "column < 1"),
                         ("node->x <=", "node->x <"), ("index - 1", "0")]:
            assert old in body
            path.write_text("#include <ultra64.h>\n" + types + HARNESS + body.replace(old, new) + RUN + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
        print(opt, "native boundary grid and four negative controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        for words in images(Path(folder)):
            guest(words)
        native(Path(folder))
