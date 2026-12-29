"""Verify the flare list renderer against the installed build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_list_render_1517e28c_oracle as guest
from tools.tests import game_list_render_1517e28c_native as native
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1AB530.c.o"
NAME = "func_1517E28C"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 540 and refs == bindings and len(refs) == 21
    # Both paths test the projection result against one, then read sample2A
    # and reload flags2E exactly once. Retail uses ordinary branches and
    # rejoins at word 92. IDO uses likely branches and joins at 93.
    before = list(struct.unpack(">135I", raw))
    assert before[65:77] == [
        0x50530003, 0x960D002A, 0x02608825, 0x960D002A,
        0x3401FFFC, 0x241200FF, 0x51A10003, 0x9202002E,
        0x2412FFFF, 0x9202002E, 0x10000011, 0x30590002,
    ]
    assert before[92] == before[76]
    after = before.copy()
    after[65:77] = [
        0x10530002, before[70], before[67], before[68],
        before[69], 0x11A10004, 0, before[73],
        0x10000012, before[74], 0x10000010, before[72],
    ]
    assert struct.pack(">135I", *after) == fitted
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    indices = [i for i in range(135) if before[i] != after[i]]
    assert [int(r["offset"], 0) for r in rows] == [i*4 for i in indices]
    for row, i in zip(rows, indices):
        assert i*4 not in refs and row["omit"] == "false" and not row["insert_after"]
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert int(row["expected"], 0) == before[i]
        assert int(row["replacement"], 0) == after[i]

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    def retail(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        offset = addr - 0x14FD2B50
        data = rom[offset:offset + size]
        assert elf[pos:pos + size] == data
        return list(struct.unpack(f">{size // 4}I", data))

    code = list(bound_blob(raw, refs, symbols))
    truth = retail(guest.ENTRY, 540)
    assert list(bound_blob(fitted, bindings, symbols)) == truth
    call, = retail(0x14FD2B50 + 0x46FD0, 4)
    assert call == 0x0C000000 | ((guest.ENTRY >> 2) & 0x03FFFFFF)
    report = guest.run(code, truth)
    print("guest", report["cases"], report["visited_words"], report["complete_private_equal_cases"])
    assert report["cases"] == report["complete_private_equal_cases"] == 1024

    source = (GAME / "src/game/generated_1AB530.c").read_text()
    start = source.index("Gfx *" + NAME + "(Gfx *commands")
    body = source[start:source.index("\n}", start)+2]
    text, count = native.harness(body)
    assert text.count(body) == 1 and count == 745

    def execute(candidate, opt):
        path = tmp / "list.c"
        path.write_text(text.replace(body, candidate))
        exe = path.with_suffix("")
        subprocess.run(native.native_command(opt) + [path, "-o", exe], cwd=ROOT, check=True)
        return subprocess.run([exe], timeout=30, capture_output=True).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert execute(body, opt) == 0
    for old, new in [("(s32)((u32)node->depth2C - sampleDepth)", "((u32)node->depth2C - sampleDepth)"),
                     ("if (strength != 1)", "if (strength == 0)"),
                     ("                    flags = node->flags2E;", "")]:
        assert old in body
        assert execute(body.replace(old, new), "-O2") in (11, 12)
    print("native cases per profile", count, "three controls rejected")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
