"""Check the recursive matrix resolver's success path and remaining key move."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_matrix_pair_resolver_recovery as recovery

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_5D2C0.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_15031070"


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = tmp / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 336 and len(fitted) == 340
    assert {i + (4 if i >= 192 else 0): r for i, r in refs.items()} == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0)//4 for r in rows] == [15, 27, 42, 44, 45, 47]
    words = list(struct.unpack(">84I", raw))
    for row in rows:
        offset = int(row["offset"], 0)
        assert row["omit"] == "false" and offset not in refs
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert words[offset//4] == int(row["expected"], 0)
        words[offset//4] = int(row["replacement"], 0)
        if offset == 188:
            assert int(row["insert_after"], 0) == 0x00402825
            assert row["insert_after_relocations"] == "-"
            words.insert(48, 0x00402825)
        else:
            assert not row["insert_after"] and not row["insert_after_relocations"]
    assert struct.pack(">85I", *words) == fitted
    assert words[68:71] == [0xAE0F0000, 0x1000000A, 0x24020001]
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == recovery.screen.ENTRY
    pos = elf_slot_offset(elf, symbols[NAME], 340)
    case = recovery.GameMatrixPairResolverRecoveryTests()
    case.out = case.path = tmp
    case.root = ROOT
    case.words = list(bound_blob(raw, refs, symbols))
    case.retail = list(struct.unpack_from(">85I", rom, recovery.screen.ROM))
    assert list(bound_blob(fitted, links, symbols)) == case.retail
    assert elf[pos:pos+340] == struct.pack(">85I", *case.retail)
    case.lookup = dict(zip(range(recovery.LOOKUP, recovery.LOOKUP + 112, 4),
                           struct.unpack_from(">28I", rom, 0x5EE0C)))
    case.test_all_routes_full_returns_public_reads_writes_and_recursion_coverage()
    case.test_output_aliases_fields_page_and_each_other_preserve_store_order()
    case.test_original_lookup_connection_and_incoming_actor_secondary_home_mutations()
    case.test_lazy_failed_routes_required_storage_and_unclamped_word_address_wrap()
    source = (GAME / UNIT).read_text()
    start = source.index("s32 " + NAME + "(u8 *node,")
    case.qualify_native_candidate(source[start:source.index("\n}", start)+2])
    # The wrapper compiler requires paths relative to the checkout.
    with tempfile.TemporaryDirectory(dir=GAME / "build") as work:
        case.out = Path(work)
        # Use the production IDO warning flags for anonymous SDK unions.
        profiles = recovery.route.screen.PROFILES
        with patch.dict(profiles, o2g3=[*profiles["o2g3"], "-woff", "649,838"]):
            case.test_actual_matrix_wrapper_connection_and_recursive_resolver_paths()
        print("caller", json.loads((case.out / "caller.json").read_text()))
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
