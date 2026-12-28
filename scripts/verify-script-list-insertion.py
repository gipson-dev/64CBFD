"""Check ordered insertion against the current object, US image and list oracle."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_script_sorted_insert_oracle as oracle

UNIT = "src/game_C8950.c"
NAME = "func_1509B810"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "insert.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 236
    assert refs == bindings == {0: [("R_MIPS_HI16", "D_800D2F48")],
                                12: [("R_MIPS_LO16", "D_800D2F48")]}
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        guards = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in guards] == [20, 28]
    patched = bytearray(code)
    for row in guards:
        offset = int(row["offset"], 0)
        assert struct.unpack_from(">I", code, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, offset, int(row["replacement"], 0))
    assert patched == fitted
    rom = GAME / "conker.us.bin"
    elf = (GAME / "build/conker.us.elf").read_bytes()
    retail = rom.read_bytes()
    for addr, start, size in [(oracle.ENTRY, 0xC8CC0, 236), (0x1509B5AC, 0xC8A5C, 344)]:
        at = elf_slot_offset(elf, addr, size)
        assert elf[at:at+size] == retail[start:start+size]
    (tmp / "before-conker_conker.us.bin").symlink_to(rom.resolve())

    def images(label, entry=oracle.ENTRY, base=oracle.LIST):
        # Rebase the two known address fields in the original ROM independently.
        words = list(struct.unpack_from(">59I", retail, 0xC8CC0))
        words[0] = (words[0] & 0xFFFF0000) | ((base+0x8000) >> 16)
        words[3] = (words[3] & 0xFFFF0000) | (base & 0xFFFF)
        symbols = {"D_800D2F48": base}
        normalized = list(bound_blob(bytes(patched), refs, symbols, elf_order=True))
        linked = oracle.linked(GAME / obj, label+"-fitted", entry, base)
        direct = oracle.linked(raw, label+"-raw", entry, base)
        assert words == normalized == linked
        assert [i for i in range(59) if words[i] != direct[i]] == [5, 7]
        rebound = list(bound_blob(fitted, bindings, symbols, elf_order=True))
        return [words, normalized, linked, rebound], direct

    source = (GAME / UNIT).read_text()
    start = source.index("/* Insert by the low ten kind bits")
    body = source[start:source.index("\n}", start)+2]
    with patch.object(oracle, "o", tmp), patch.object(oracle, "images", images), \
            patch.object(oracle.source, "SELECTED", body):
        guest = oracle.guest_suite()
        caller = oracle.caller_suite()
        native = oracle.native_suite()
    print("Guest", guest["cases"], "aliases", guest["aliases"], "fault cuts", guest["access_prefix_cases"])
    print("Caller", caller["cases"], "native per profile", native["positive_cases_each"],
          "controls", native["effective_controls"])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
