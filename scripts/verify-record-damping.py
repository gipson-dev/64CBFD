"""Replay the live record damping callback against retail and the SDK32 harness."""
import struct
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_record_damping_update_1513f728_match import (
    AccessBoundary, RecordDampingTests, c, g, m,
)


def main():
    name = "func_1513F728"
    obj = "build/src/game_169510.c.o"
    check_compiler({obj: [(name, 772, 6)]})
    source = (GAME / "src/game_169510.c").read_text()
    start = source.index("s32 func_1513F728(u8 *actor) {")
    body = source[start:source.index("\n}", start) + 2]
    elf_path = GAME / "build/conker.us.elf"
    elf = elf_path.read_bytes()
    offset = m.elf_slot_offset(elf, g.ENTRY, 772)

    # Reuse the behavioral checks with live inputs. The historical setup
    # expects the old 57 guards and a pre-conversion source snapshot.
    test = RecordDampingTests()
    test.root = GAME.parent
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.truth = list(struct.unpack_from(">193I", test.rom, 0x16CBD8))
    test.words = list(struct.unpack_from(">193I", elf, offset))
    test.raw_words = m.bound_blob(*m.function_blob(GAME / obj), g.symbols())
    assert test.words == test.truth == test.raw_words
    test.q = {"predecessor_elf": elf_path}
    test.receipts = {}
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp, patch.object(c, "SELECTED", body):
        test.out = Path(tmp)
        test.test_05_native32_typed_slot_and_effective_controls()
        print(test.receipts["native"], flush=True)

    test.test_03_actual_table_and_full_adopted_updater_connection()
    print(test.receipts["caller"], flush=True)
    test.test_02_independent_float32_model_aliases_and_leaf_ABI()
    print(test.receipts["guest"], flush=True)

    cuts = 0
    for case in [g.Case(ticks=i) for i in (0, 1, 3, 4, 5, 9)] + [g.Case(alias=i) for i in range(1, 5)]:
        initial = g.fixture(case)
        full = g.Oracle(test.truth, initial, case)
        full.run()
        for cut in range(full.all_accesses):
            states = []
            for words in (test.truth, test.raw_words):
                machine = g.Oracle(words, initial, case)
                machine.cut = cut
                with test.assertRaises(AccessBoundary):
                    machine.run()
                states.append(g.state(machine))
            test.assertEqual(*states)
            cuts += 1
    print("Matched access prefixes", cuts)


if __name__ == "__main__":
    main()
