"""Check the current linked-record callback against retail and replay Note 1708."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.tests import test_game_linked_record_event as events
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

NAME = "func_150F887C"
UNIT = "src/game/generated_124920.c"
OBJ = "build/" + UNIT + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.endswith(" " + UNIT) and "/cc -c " in line]
    obj = tmp / "callback.o"
    subprocess.run(cmd[:-2] + [obj, UNIT], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert (code, refs) == payload(GAME / OBJ, NAME)
    assert refs == {0x98: [("R_MIPS_26", "func_150F892C")]}
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert all(row["function"] != NAME for row in csv.DictReader(ledger))

    test = events.LinkedRecordEventTests()
    test.receipt = {}
    test.out = tmp
    test.rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, size, offset in [(events.source.ENTRY, 176, events.source.ROM),
                                  (events.PARENT, 92, events.PARENT - 0x14FD2B50),
                                  (events.TABLE + 56 * 4, 4, 0x22F478)]:
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == test.rom[offset:offset+size]
    test.truth = list(struct.unpack_from(">44I", test.rom, events.source.ROM))
    test.words = list(struct.unpack(">44I", code))
    assert test.words[38] == 0x0C000000
    test.words[38] |= (events.HELPER >> 2) & 0x3FFFFFF
    assert test.words == test.truth
    test.raw = test.words
    test.parent = list(struct.unpack_from(">23I", test.rom, events.PARENT - 0x14FD2B50))
    test.test_02_guest_commands_tags_live_reads_and_private_aliases()
    test.test_04_full_original_dispatcher()
    test.test_06_fault_prefixes_and_unsupported_NULL_inputs()

    test.values = {events.CALLER_SOURCE: (GAME.parent / events.CALLER_SOURCE).read_bytes()}
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with patch.dict(events.source.SELECTED, {NAME: body}):
        controls = events.controls()
        controls["tag_gate"] = body.replace("== ((u8 *)group)[4]", "!= ((u8 *)group)[4]")
        with patch.object(events, "controls", return_value=controls):
            test.test_05_native32_actual_C_dispatcher_and_callback()
    print(test.receipt)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
