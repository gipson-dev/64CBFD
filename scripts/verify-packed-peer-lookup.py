"""Verify findPackedPeer without the historical instruction rewrite."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_packed_peer_lookup_match import (
    PackedPeerLookupTests, integration, layout, oracle, source,
)

GAME = ROOT / "conker"
UNIT = "src/game/generated_B3020.c"


def verify(out):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True).splitlines()
    pre = next(line for line in plan if line.endswith(" > build/" + UNIT))
    unit = out / "owner.c"
    with unit.open("wb") as stream:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    fitted = source.payload(GAME / obj)
    for suffix in (".compact", ".normal.compact"):
        cmd = next(shlex.split(line) for line in plan
                   if "/cc -c " in line and obj + suffix + " " in line)
        raw = out / ("owner" + suffix)
        subprocess.run(cmd[:-2] + [raw, unit], cwd=GAME, check=True)
        assert source.payload(raw) == fitted
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == source.FUNCTION for row in csv.DictReader(stream))

    test = PackedPeerLookupTests()
    test.root, test.out = ROOT, out
    test.values = {"conker/asm/B3020.s": (GAME / "asm/B3020.s").read_bytes()}
    # The historical oracle calls its second input normalized. Supply direct
    # compiler bytes and bindings, without calling the old layout transform.
    test.normalized, test.moved = fitted
    assert len(test.normalized) == 252 and len(test.moved) == 4
    test.anchors = {"D_80087380": oracle.COUNT, "D_800D23C0": oracle.TABLE}
    test.words = layout.relocate(*fitted, test.anchors)
    test.raw_words = layout.relocate(*source.payload(raw), test.anchors)
    rom = (GAME / "conker.us.bin").read_bytes()
    test.retail = list(struct.unpack_from(">63I", rom, source.ROM))
    assert test.words == test.raw_words == test.retail
    image = (GAME / "build/conker.us.elf").read_bytes()
    pos = integration.elf_slot_offset(image, source.ENTRY, 252)
    assert image[pos:pos+252] == rom[source.ROM:source.ROM+252]
    # A negative aligned census cannot rule out computed calls.
    jal = 0x0C000000 | ((source.ENTRY >> 2) & 0x03FFFFFF)
    assert not any(w in (source.ENTRY, jal) for w, in struct.iter_unpack(">I", rom))

    owner = (GAME / UNIT).read_text()
    start = owner.index("s32 " + source.FUNCTION + "(")
    body = owner[owner.rindex("typedef struct {", 0, start):owner.index("\n}", start)+2]
    test.cases = list(oracle.cases())
    test.test_02_independent_algorithm_complete_state_and_readonly_public_memory()
    test.test_03_fired_access_cuts_empty_gate_and_private_alias()
    test.test_04_wide_counts_and_fullword_entry_abi()
    with patch.object(source, "FITTED", body):
        test.test_05_native32_numeric_fixture_corpus_and_all_halfword_views()
    test.test_08_independent_GNU_maps_execute_code_globals_and_rows()
    test.test_09_synthetic_fullword_call_windows_and_original_argument_homes()
    for result in sorted(out.glob("*.json")):
        print(result.name, result.read_text().strip())


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
