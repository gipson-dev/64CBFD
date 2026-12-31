"""Check the sequence application and focus query against its linked and retail US slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_15021DB8"
OWNER = "build/src/game/generated_49D30.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def check_guards(obj, name, size, sites, final_sites, count):
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / OWNER, name)
    assert len(raw) == len(fitted) == size and len(refs) == sites and len(bindings) == final_sites
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    offsets = [i for i in range(0, size, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == count and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    return raw, refs, fitted, bindings, offsets


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "focus.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs, fitted, bindings, offsets = check_guards(obj, NAME, 620, 24, 24, 62)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x15021DB8
    at = elf_slot_offset(elf, symbols[NAME], 620)
    rom = (GAME / "conker.us.bin").read_bytes()

    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+620]
    assert elf[at:at+620] == retail
    truth = struct.unpack(">155I", retail)
    assert tuple(bound_blob(fitted, bindings, symbols)) == truth

    # Check the raw sentinel literal and loop tail before any word patches.
    pool = tmp / "pool.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, pool],
                   check=True)
    assert pool.read_bytes()[0x30:0x34] == bytes.fromhex("C7C34F80")
    symbols[".rodata"] = 0x800969E0
    assert refs[55 * 4] == [("R_MIPS_HI16", "D_800C3688")]
    apply_name = "func_15020EC4"
    code, links, padded, targets, _ = check_guards(obj, apply_name, 2248, 72, 70, 397)
    assert links[153 * 4] == [("R_MIPS_HI16", "D_800C3671")]
    assert links[218 * 4] == [("R_MIPS_LO16", "D_800C3671")]
    assert pool.read_bytes()[16:32] == bytes.fromhex("C61C3C00" + "3C23D70A" * 3)
    assert symbols[apply_name] == 0x15020EC4
    slot = elf_slot_offset(elf, symbols[apply_name], len(code))
    start = symbols[apply_name] - 0x15000000 + 0x2D4B0
    expected = rom[start:start + len(code)]
    assert elf[slot:slot + len(code)] == expected
    assert tuple(bound_blob(padded, targets, symbols)) == struct.unpack(">562I", expected)
    print("562 application words verified, 397 guards, 72 raw and 70 padded relocations")
    actor = "func_1502178C"
    code, links, padded, targets, _ = check_guards(obj, actor, 1580, 34, 34, 235)
    assert links[86 * 4] == [("R_MIPS_LO16", "D_800C3958")]
    assert links[95 * 4] == [("R_MIPS_HI16", "D_800C3C88")]
    assert links[99 * 4] == [("R_MIPS_HI16", "D_800D35DC")]
    assert symbols[actor] == 0x1502178C
    slot = elf_slot_offset(elf, symbols[actor], len(code))
    start = symbols[actor] - 0x15000000 + 0x2D4B0
    linked = struct.pack(">395I", *bound_blob(padded, targets, symbols))
    assert linked == elf[slot:slot+1580] == rom[start:start+1580]
    print("395 actor channel words verified, 235 guards and 34 relocation sites")
    words = tuple(bound_blob(raw, refs, symbols))
    # Computing the column offset first recovers these four register choices.
    for i in (46, 51, 88, 96):
        assert i * 4 not in offsets and words[i] == truth[i]
    assert words[140:] == truth[140:]
    assert all(i < 142 * 4 for i in offsets)
    print("155 focus words verified, 62 guards, 24 relocation sites and direct loop tail checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
