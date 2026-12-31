"""Check the current shared overlay against the US image and callback models."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_shared_overlay_pass as overlay
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_shared_overlay_native as native
from tools.tests.test_game_shared_overlay_pass import SharedOverlayPassTests


def verify(folder):
    source = "src/game_45B80.c"
    target = "build/" + source + ".o"
    plan = subprocess.check_output(["make", "-n", "-W", source, target], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + target + ".compact " + source)]
    owner = (GAME / source).read_text()
    start = owner.index("s32 func_150198FC(Gfx *commands) {")
    body = owner[start:owner.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        obj = Path(tmp) / "overlay.o"
        subprocess.run(command[:-2] + [obj, source], cwd=GAME, check=True)
        raw, refs = payload(obj, overlay.FUNCTION)
    fitted, bindings = payload(GAME / target, overlay.FUNCTION)
    assert len(raw) == len(fitted) == 700 and (len(refs), len(bindings)) == (53, 55)
    changed = [i for i in range(0, 700, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(changed) == 44 and min(changed) == 54 * 4 and max(changed) == 120 * 4
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == overlay.FUNCTION]
    assert [int(row["offset"], 0) for row in rows] == changed
    for offset, row in zip(changed, rows):
        for field, code, links in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[field], 0) == struct.unpack_from(">I", code, offset)[0]
            reloc = ";".join(":".join(pair) for pair in links.get(offset, [])) or "-"
            assert row[field + "_relocations"] == reloc

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    offset = elf_slot_offset(elf, overlay.ENTRY, 700)
    retail = (GAME / "conker.us.bin").read_bytes()[overlay.ROM:overlay.ROM+700]
    assert elf[offset:offset+700] == retail
    call = elf_slot_offset(elf, 0x15018B68, 16)
    assert struct.pack(">I", 0x0C000000 | ((overlay.ENTRY >> 2) & 0x3FFFFFF)) in elf[call:call+16]

    # Supply this build directly, bypassing the historical predecessor fixture.
    test = SharedOverlayPassTests()
    test.root, test.out = GAME.parent, folder
    test.truth = list(struct.unpack(">175I", retail))
    test.raw = list(bound_blob(raw, refs, symbols))
    test.words = list(bound_blob(fitted, bindings, symbols, elf_order=True))
    assert test.words == test.truth
    with patch.object(overlay, "SELECTED", body):
        test.test_02_complete_semantics_all_byte_domains_live_callbacks_and_175_words()
        test.test_03_all_access_fault_prefixes_and_repeated_counter_transitions()
        # The historical harness predates the Gfx pointer prototypes.
        # Generate declarations and helper definitions from the same signatures.
        apis = native.APIS.copy()
        for address in (0x151D6778, 0x15172F70, 0x15181EE0, 0x1517F564, 0x1508FD38):
            apis[address] = ("Gfx *", ("Gfx *",))
        apis[0x151D5E90] = ("Gfx *", ("Gfx *", "u32", "u32", "u32"))
        apis[0x1517E28C] = ("Gfx *", ("Gfx *", "s32"))
        apis[0x151674F8] = ("Gfx *", ("Gfx *", "s32", "s16", "s32"))
        header = native.HEADER.split("s32 func_151D6778(")[0]
        for address, (result, args) in apis.items():
            header += f"{result} func_{address:08X}({','.join(args)});\n"
        with patch.object(native, "APIS", apis), patch.object(native, "HEADER", header):
            test.test_06_native32_actual_C_O2_O0_UBSan_and_eight_effective_controls()
    assert (GAME / source).read_text() == owner
    for name in ("guest", "faults", "native"):
        print(name, json.loads((folder / (name + ".json")).read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp:
        verify(Path(tmp))
