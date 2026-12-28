"""Check inline owner identity selection, release and dispatch."""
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
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests import test_game_inline_owner_identity_match as suite
source = suite.source

UNIT = "src/game_DBA60.c"
NAME = "func_150AEDF8"


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert "--function-object " + NAME not in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "identity.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 172
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    offsets = [i for i in range(0, 172, 4)
               if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert [int(row["offset"], 0) for row in rows] == offsets
    assert offsets == [0x50] and refs == bindings
    assert code[80:84].hex() == rows[0]["expected"][2:].lower() == "54990013"
    assert fitted[80:84].hex() == rows[0]["replacement"][2:].lower() == "57240013"
    assert rows[0]["expected_relocations"] == rows[0]["replacement_relocations"] == "-"
    test = suite.InlineOwnerIdentityTests()
    test.out = tmp
    test.receipt = {}
    test.values = {key: (GAME.parent / key).read_bytes() for key in (
        'conker/src/game_1944C0.c', 'conker/conker.us.bin', source.CALLER_SOURCE,
        source.SOURCE, 'conker/build/conker.us.elf')}
    elf = test.values['conker/build/conker.us.elf']
    rom = test.values['conker/conker.us.bin']
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    test.truth = list(struct.unpack_from('>43I', rom, source.ROM))
    test.parent = list(struct.unpack_from('>23I', rom, 0x1768E4))
    test.registry = struct.unpack_from('>74I', rom, source.TABLE_ROM)
    test.helper = list(struct.unpack_from('>28I', rom, 0x196BDC))
    test.retained_parent = list(struct.unpack_from('>23I', elf, elf_slot_offset(elf, suite.PARENT, 92)))
    test.retained_helper = list(struct.unpack_from('>28I', elf, elf_slot_offset(elf, suite.RELEASE, 112)))
    test.words = list(bound_blob(fitted, bindings, symbols, elf_order=True))
    test.raw = list(bound_blob(code, refs, symbols, elf_order=True))
    at = elf_slot_offset(elf, source.ENTRY, 184)
    assert test.words == test.truth and test.parent == test.retained_parent
    assert elf[at:at+184] == rom[source.ROM:source.ROM+184]
    assert elf[at+172:at+184] == bytes(12)
    assert struct.unpack_from('>74I', elf, elf_slot_offset(elf, suite.TABLE, 296)) == test.registry
    test.test_02_byte_ABI_identity_priority_keys_and_aliases()
    test.test_03_retained_release_helper_and_late_kind()
    test.test_04_original_and_retained_full_dispatchers()
    print(test.receipt, flush=True)
    text = (GAME / UNIT).read_text()
    start = text.index('void ' + NAME + '(struct260 *record, s32 eventAddress, u8 command) {')
    body = text[start:text.index('\n}', start)+2]
    with patch.object(source, 'SELECTED', body):
        controls = suite.controls()
        controls["missing_second"] = body.replace("*(s32 *)(event + 4) == currentIdentity", "0")
        controls["wrong_replacement"] = body.replace("state->value = *(s32 *)(event + 4);",
                                                     "state->value = firstIdentity;")
        controls["wrong_priority"] = body.replace("if (firstIdentity == currentIdentity)",
            "if (firstIdentity == currentIdentity && *(s32 *)(event + 4) != currentIdentity)")
        controls["half_word"] = body.replace("firstIdentity = *(s32 *)event;", "firstIdentity = *(s16 *)event;")
        assert len(set(controls.values())) == 12 and body not in controls.values()
        with patch.object(suite, 'controls', return_value=controls):
            test.test_05_native32_actual_C_release_and_typed_dispatch()
    print(test.receipt['native'])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
