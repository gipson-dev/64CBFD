"""Check the dual actor emitter against its linked and retail US slots."""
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
NAME = "func_150B37C8"
OWNER = "build/src/game/generated_DFBF0.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "emitter.o"
    subprocess.run([*cmd[:-2], obj, "src/game/generated_DFBF0.c"], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 736
    assert refs == bindings and len(refs) == 10
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff08")
    # Descriptor setup and the first random draws now use retail registers.
    for i in (15, 20, *range(30, 36), *range(38, 47), 50, 51, 53, 102):
        assert raw[4*i:4*i+4] == fitted[4*i:4*i+4]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 736, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 81 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150B37C8
    at = elf_slot_offset(elf, symbols[NAME], 736)
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0xE0C78:0xE0F58]
    assert elf[at:at+736] == retail
    assert list(bound_blob(fitted, bindings, symbols, elf_order=True)) == list(struct.unpack(">184I", retail))
    # Two alignment words separate the body from the next function.
    assert elf[at+736:at+744] == rom[0xE0F58:0xE0F60] == bytes(8)
    callback = elf_slot_offset(elf, 0x8008A444, 4)
    assert elf[callback:callback+4] == rom[0x22EF04:0x22EF08] == struct.pack(">I", symbols[NAME])
    print("184 words, 81 guards, 10 relocations and registry slot 5 verified")
    if "--replay" in sys.argv:
        from tools.tests import game_dual_actor_emitter_150b37c8_guest as guest

        words = bound_blob(raw, refs, symbols, elf_order=True)
        original = struct.unpack(">184I", retail)
        seen = set()
        for count, case in enumerate(guest.cases(), 1):
            a = guest.check(original, case)
            b = guest.check(words, case)
            assert (a.calls, a.observations, a.r, a.f, a.fcsr) == (
                b.calls, b.observations, b.r, b.f, b.fcsr)
            seen.update(a.visits)
        assert count == 680 and len(seen) == 184
        print("680 guest cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
