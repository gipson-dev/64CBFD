"""Check the menu reset loops, sentinel writes and original caller window."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests import test_game_menu_state_reset_match as suite
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = suite.ROOT / "conker"
UNIT = "src/game_33990.c"
NAME = "func_15007778"


def slot(path):
    text, symbols, refs = parse_object(path)
    start = symbols[NAME]["value"]
    assert symbols[NAME]["size"] == 176
    return text[start:start+176], {i-start: r for i, r in refs.items() if start <= i < start+176}


def controls():
    body = suite.source.SELECTED
    mutations = {
        "wrong_word": ("unk18 = -1", "unk18 = 0"),
        "wrong_half": ("D_800BE3DC = -1", "D_800BE3DC = 0"),
        "wrong_flag": ("D_800BE3DE = 0", "D_800BE3DE = 1"),
        "wrong_ready": ("D_80082BC0 = 1", "D_80082BC0 = 0"),
        "short_indirect": ("i < 27", "i < 26"),
        "short_direct": ("D_800D2E60 + 9", "D_800D2E60 + 8"),
        "lost_sentinel": ("D_800BE3D8.byte0 = ", ""),
        "clobbered_padding": ("for (i = 0;;)", "((u8 *)&D_800BE3F8)[0] = 0; for (i = 0;;)"),
    }
    assert all(body.count(old) == 1 for old, new in mutations.values())
    return {key: body.replace(old, new) for key, (old, new) in mutations.items()}


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "reset.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = slot(raw)
    fitted, bindings = slot(GAME / obj)
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert [int(r["offset"], 0)//4 for r in rows] == [25, 26, 27, *range(33, 42)]
    patched = bytearray(code)
    relocated = refs.copy()
    for row in rows:
        at = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, at)[0] == int(row["expected"], 0)
        assert (",".join(":".join(r) for r in refs.get(at, [])) or "-") == row["expected_relocations"]
        struct.pack_into(">I", patched, at, int(row["replacement"], 0))
        relocated.pop(at, None)
        if row["replacement_relocations"] != "-":
            relocated[at] = [tuple(row["replacement_relocations"].split(":"))]
    assert (patched, relocated) == (fitted, bindings)

    test = suite.ResetTests()
    test.out = tmp
    rom = (GAME / "conker.us.bin").read_bytes()
    test.values = {"conker/conker.us.bin": rom}
    test.truth = list(struct.unpack_from(">44I", rom, suite.source.ROM))
    test.words = list(bound_blob(fitted, bindings, elf_order=True))
    test.raw = list(bound_blob(code, refs, elf_order=True))
    assert test.words == test.truth
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for addr, start, size in [(suite.source.ENTRY, suite.source.ROM, 184),
                              (0x151DE8F0, 0x151DE8F0-0x14FD2B50, 84)]:
        offset = suite.elf_slot_offset(elf, addr, size)
        assert elf[offset:offset+size] == rom[start:start+size]
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(")
    with patch.object(suite.source, "SELECTED", source[start:source.index("\n}", start)+2]), \
            patch.object(suite, "semantic_controls", controls):
        test.test_06_sdk_native32_and_effective_semantic_controls()
        test.test_02_guest_states_and_canaries()
        test.test_03_pointer_aliases_and_reload_faults()
        test.test_04_fired_original_fault_prefixes()
        test.test_05_signed_byte_opcode_controls()
        test.test_07_real_caller_and_void_no_argument_ABI()
    print(test.receipt)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
