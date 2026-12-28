"""Check the direct list-key sort and replay its guest and native cases."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_list_key_sort_match import GameListKeySortMatchTests, screen

NAME = "func_151406AC"
ENTRY = 0x151406AC
SOURCE = "src/game_169510.c"
OBJ = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and OBJ + ".compact " in line]
    raw = tmp / "raw.o"
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 288 and len(refs) == 2
    assert code[:4] == bytes.fromhex("27bd fec8")
    assert (code, refs) == payload(GAME / OBJ, NAME)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == NAME for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY == screen.ENTRY
    with (GAME / "conker.us.bin").open("rb") as rom:
        for address in (0x8008BA6C, 0x8008C634):
            rom.seek(address - 0x8008BA6C + 0x23052C)
            offset = elf_slot_offset(elf, address, 4)
            assert rom.read(4) == elf[offset:offset+4] == struct.pack(">I", ENTRY)
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(292)
    offset = elf_slot_offset(elf, ENTRY, 292)
    words = list(bound_blob(code, refs, symbols))
    assert struct.pack(">72I", *words) + bytes(4) == retail == elf[offset:offset+292]
    return words, list(struct.unpack(">73I", retail))


def replay(tmp):
    case = GameListKeySortMatchTests()
    case.path = case.output = tmp
    case.words, case.retail = verify(tmp)
    source = (GAME / SOURCE).read_text()
    start = source.index("s32 " + NAME + "(", source.index("} SortNode169510;"))
    body = source[start:source.index("\n}", start)+2]
    assert screen.DECLARATIONS.split("extern")[0].strip() in source
    with patch.object(screen, "SELECTED", body):
        case.test_native_full_storage_halfword_value_sweep_and_bypass()
    case.test_retail_preconditions_empty_head_and_negative_sentinel_walk()
    case.test_full_guest_storage_stability_keys_tables_tokens_and_traces()
    case.test_all_nonzero_bypass_halfwords_no_external_access()
    print("5760 guest list cases, 65535 bypass values and 132031 native cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        replay(Path(directory))
