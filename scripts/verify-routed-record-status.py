"""Check the eight-record route snapshots, remaining guards and US slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests import game_record_status_update_150de32c_oracle as guest
from tools.tests import game_record_status_update_150de32c_native as native

NAME = "func_150DE32C"
SOURCE = "src/game/generated_10B7D0.c"
OWNER = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    raw = tmp / "routes.o"
    subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
    fitted = GAME / OWNER
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 300 and len(refs) == len(bindings) == 9
    assert code[:60] == output[:60]
    assert code[32:36] == bytes.fromhex("27b50048")  # s5 = sp + 0x48
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, 300, 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 27 and changed == [int(r["offset"], 0) for r in rows]
    for i, row in zip(changed, rows):
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        for key, data, table in (("expected", code, refs), ("replacement", output, bindings)):
            assert struct.unpack_from(">I", data, i)[0] == int(row[key], 0)
            reloc = ";".join(":".join(pair) for pair in table.get(i, [])) or "-"
            assert row[key + "_relocations"] == reloc

    elf = (GAME / "build/conker.us.elf").read_bytes()
    slot = elf_slot_offset(elf, guest.ENTRY, 300)
    rom = (GAME / "conker.us.bin").read_bytes()[0x10B7DC:0x10B908]
    assert struct.pack(">75I", *guest.words(fitted)) == elf[slot:slot+300] == rom
    programs = [guest.words(path) for path in (raw, fitted)]
    visited = [set(), set()]
    cases = list(guest.cases())
    for case in cases:
        initial = guest.fixture(case)
        for coverage, words in zip(visited, programs):
            model = guest.Oracle(words, initial, case).run()
            guest.check(model, initial, case)
            coverage.update(model.visits)
    assert len(cases) == 480 and all(len(v) == 75 for v in visited)
    print("75 retail words, 27 guards, 480 cases per stream")

    # The historical fixture defaults to its original source. Exercise today's body.
    source = (GAME / SOURCE).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start)+2]
    with patch.multiple(native, out=tmp, selected=body, header=source[:source.index("/* Query eight")]):
        native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
