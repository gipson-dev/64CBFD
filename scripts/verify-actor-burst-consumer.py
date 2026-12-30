"""Check the installed actor burst callback against US code and the packet oracle."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_burst_consumer_recovery as model

OWNER = "build/src/game/generated_1D43B0.c.o"
NAME = "func_151A6F00"
ENTRY = 0x151A6F00


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "burst.o"
    subprocess.run([*args[:-2], obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    assert len(code) == 1260 and len(refs) == 23
    assert (code, refs) == payload(GAME / OWNER, NAME)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, len(code))
    retail = rom[0x1D43B0:0x1D43B0 + len(code)]
    assert elf[pos:pos + len(code)] == retail
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    callers = [offset + 0x15000000 - 0x2D4B0 for offset in range(0x2D4B0, 0x2275E0, 4)
               if rom[offset:offset + 4] == call]
    assert callers == [0x150292D4, 0x150293E8, 0x1506A6E4, 0x150B28DC, 0x150DF288, 0x151A6DD0]
    for address in callers:
        at = elf_slot_offset(elf, address, 4)
        assert elf[at:at + 4] == call

    # Use today's source and compiler output in the behavioral tests. The
    # historical recovery suite's setup compiles its frozen candidate.
    symbols = {name: model.MEMCPY if name == "memcpy" else int(name.split("_")[1], 16)
               for rows in refs.values() for _, name in rows}
    test = model.GameActorBurstConsumerRecoveryTests()
    test.root = GAME.parent
    test.out = tmp
    test.words = list(bound_blob(code, refs, symbols, elf_order=True))
    test.retail = list(struct.unpack(">315I", retail))
    assert test.words == test.retail
    source = (GAME / args[-1]).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    end = source.index(";", source.index("typedef char BurstAnimationSize1D43B0")) + 1
    header = (GAME / "include/structs.h").read_text()
    vertex_end = header.index("} vertex;") + len("} vertex;")
    vertex = header[header.rindex("typedef struct {", 0, vertex_end):vertex_end]
    records = vertex + "\n" + source[source.index("typedef struct {"):end]
    with patch.object(model.source, "SELECTED", body), patch.object(model.source, "RECORD", records):
        test.test_08_native32_all_kind_paths_count_snapshot_and_feedback()
        test.test_03_signed_counts_stop_at_effective_factory_boundaries()
        test.test_04_zero_divisor_guest_break_and_empty_count_boundaries()
        test.test_02_all_kinds_counts_outcomes_and_callback_mutations()
    print(f"{NAME} verified 315 words, 23 bindings, six callers and guest and native behavior")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
