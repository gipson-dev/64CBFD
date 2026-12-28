"""Check the color-table reset, slot aliases, connected calls and address fold."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests import test_game_color_table_reset as suite

source = suite.source
GAME = suite.ROOT / "conker"
UNIT = "src/game/generated_E4070.c"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    test = suite.ColorTableResetTests()
    test.output = tmp
    test.obj = tmp / "reset.o"
    subprocess.run([*cmd[:-2], test.obj, UNIT], cwd=GAME, check=True)
    owner = tmp / "qualified-padded.o"
    owner.symlink_to((GAME / obj).resolve())
    raw, refs = source.payload(test.obj)
    fitted, bindings = source.payload(owner)
    assert len(raw) == 168 and len(fitted) == 164
    assert source.payload(source.original(suite.ROOT, tmp)) == (fitted, bindings)
    source.validate_layout(suite.SYMBOLS)
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == source.FUNCTION]
    assert [int(r["offset"], 0)//4 for r in rows] == list(range(25, 38))
    assert [int(r["offset"], 0) for r in rows if r["omit"] == "true"] == [104]
    patched = bytearray(raw)
    relocated = refs.copy()
    for row in rows:
        at = int(row["offset"], 0)
        assert struct.unpack_from(">I", raw, at)[0] == int(row["expected"], 0)
        assert (",".join(":".join(r) for r in refs.get(at, [])) or "-") == row["expected_relocations"]
        struct.pack_into(">I", patched, at, int(row["replacement"], 0))
        relocated.pop(at, None)
        if row["replacement_relocations"] != "-":
            relocated[at] = [tuple(row["replacement_relocations"].split(":"))]
    # The first two slots share a signed-low-adjusted upper address in the US layout.
    assert refs[104] == [("R_MIPS_HI16", "D_800D989C")]
    del patched[104:108]
    relocated = {i - 4 if i > 104 else i: v for i, v in relocated.items() if i != 104}
    assert (patched, relocated) == (fitted, bindings)

    test.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    at = source.elf_slot_offset(elf, source.ENTRY, 164)
    assert elf[at:at+164] == test.rom[source.ROM:source.ROM+164]
    test.truth, test.raw, test.fitted = test.gnu_images(suite.SYMBOLS, source.ENTRY, "us")
    assert test.truth == list(struct.unpack_from(">41I", test.rom, source.ROM))
    test.cases = list(suite.corpus())
    test.native_cases = [c for c in test.cases if c.alias is None]
    test.connected = {}
    for entry, words in ((suite.REMOVE, 28), (suite.SLOT_UPDATE, 20), (suite.FALLBACK, 8),
                         (suite.CREATE, 40), (suite.ALLOCATE, 28), (suite.INITIALIZE, 20)):
        start = entry - 0x15000000 + 0x2D4B0
        at = source.elf_slot_offset(elf, entry, words*4)
        assert elf[at:at+words*4] == test.rom[start:start+words*4]
        test.connected.update(zip(range(entry, entry+words*4, 4),
                                  struct.unpack_from(f">{words}I", test.rom, start)))
    text = (GAME / UNIT).read_text()
    start = text.index("void " + source.FUNCTION + "(void) {")
    test.receipt = {}
    with patch.object(source, "SELECTED", text[start:text.index("\n}", start)+2]):
        test.test_03_native32_typed_pointer_slots_and_effective_controls()
        test.test_02_complete_semantics_ordering_and_guest_aliases()
        test.test_04_actual_factory_and_release_wrappers_bounded_lower_providers()
        test.test_05_actual_slot5_window_and_full_52_word_dispatcher()
        test.test_07_independent_GNU_rebases_and_pair_boundary_gate()
    print(len(test.native_cases), "native cases per profile", test.receipt)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
