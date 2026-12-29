"""Check category height boundaries, exact guards and caller behavior."""
import csv
import runpy
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests.test_game_category_boundaries_match import (
    CategoryBoundaryMatchTests, elf_slot_offset, layout, oracle, source,
)

from verify_ido_slots import payload

GAME = ROOT / "conker"

UNIT = "src/game/translation_units/category_boundaries.c"
BASE = "D_8009D9C0"


def literal_sites(obj, symbol):
    # The retail oracle treats the three contiguous floats as independent
    # symbols. Validate every addend before splitting them for its linker.
    data, refs = payload(obj, source.FUNCTION)
    code = bytearray(data)
    for hi, lo, offset in [(4, 8, 0), (12, 20, 4), (412, 416, 8)]:
        for at, kind, addend in [(hi, "R_MIPS_HI16", 0), (lo, "R_MIPS_LO16", offset)]:
            if refs.get(at) != [(kind, symbol)] or struct.unpack_from(">H", code, at+2)[0] != addend:
                raise ValueError("Unexpected category boundary literal binding")
            refs[at] = [(kind, f"D_{0x8009D9C0 + offset:08X}")]
            struct.pack_into(">H", code, at+2, 0)
    return bytes(code), refs


def check_pool(obj):
    read_pool = runpy.run_path(str(ROOT / "scripts/verify-game-math-pools.py"))["read_pool"]
    if read_pool(obj) != struct.pack(">3f4x", -10000., 10000., 100000.):
        raise ValueError("Unexpected category boundary constants")
    literal_sites(obj, ".rodata")


def verify(out):
    obj = "build/src/game/generated_B3020.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    target = obj + ".category_boundaries.compact"
    assert f"--literal-object {BASE}={target}" in plan
    cmd, = [shlex.split(part) for line in plan.splitlines() for part in line.split(" && ")
            if f" -o {target} {UNIT}" in part]
    raw = out / "category.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    check_pool(raw)
    code, refs = literal_sites(raw, ".rodata")
    fitted = literal_sites(GAME / obj, BASE)
    expected, bindings = fitted
    assert len(code) == len(expected) == 448 and refs == bindings and len(refs) == 20
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == source.FUNCTION]
    offsets = [i for i in range(0, 448, 4) if code[i:i+4] != expected[i:i+4]]
    assert offsets == [4*i for i in (87, 88, 89, 90, 91, 92)]
    assert offsets == [int(row["offset"], 0) for row in rows]
    for at, row in zip(offsets, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, data in (("expected", code), ("replacement", expected)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, at)[0]
            assert row[key + "_relocations"] == (":".join(refs[at][0]) if at in refs else "-")

    test = CategoryBoundaryMatchTests()
    test.root, test.out = ROOT, out
    rom = (GAME / "conker.us.bin").read_bytes()
    test.values = {"conker/asm/B3020.s": (GAME / "asm/B3020.s").read_bytes(),
                   "conker/conker.us.bin": rom}
    test.raw, test.bindings = code, refs
    test.normalized, test.moved = fitted
    test.words = layout.relocate(code, refs, oracle.DEFAULT)
    test.normalized_words = layout.relocate(*fitted, oracle.DEFAULT)
    test.retail = list(struct.unpack_from(">112I", rom, source.ROM))
    assert test.normalized_words == test.retail
    image = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(image, source.ENTRY, 448)
    assert image[pos:pos+448] == rom[source.ROM:source.ROM+448]

    owner = (GAME / UNIT).read_text()
    start = owner.index("s32 " + source.FUNCTION + "(void) {")
    body = owner[start:owner.index("\n}", start)+2]
    test.cases = list(oracle.cases())
    with patch.object(source, "SELECTED", body):
        test.test_03_native32_full_buffers_and_effective_source_negatives()
    test.test_04_fired_retail_access_cuts_and_explicit_raw_order_boundary()
    test.test_05_actual_returning_caller_window()
    test.test_09_backed_guest_stack_aliases_and_out_of_range_categories()
    test.test_10_GNU_normalized_code_identity_all20_bindings_and_rebased_execution()
    test.test_02_independent_reference_and_ordered_public_stores()
    test.test_08_full_literal_states_and_raw_private_trace_on_complete_corpus()
    for result in sorted(out.glob("*.json")):
        print(result.name, result.read_text().strip())


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--check-pool":
        check_pool(Path(sys.argv[2]))
        sys.exit(0)
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
