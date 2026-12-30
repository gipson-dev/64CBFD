"""Verify direct object event retargeting against the US registry and image."""
from pathlib import Path
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import function_span
from tools.tests import test_game_object_event_retarget_match as replay


def main():
    source = replay.source
    obj = "build/src/game_1FFF60.c.o"
    check_compiler({obj: [(source.FUNCTION, 188, 3)]})
    image = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(image) if name}
    assert symbols[source.FUNCTION] == source.ENTRY
    offset = elf_slot_offset(image, source.ENTRY, 188)

    # Use the behavior checks without loading the historical guarded snapshot.
    case = replay.ObjectEventRetargetTests()
    case.receipt = {}
    case.rom = (GAME / "conker.us.bin").read_bytes()
    addresses = struct.iter_unpack(">I", case.rom)
    assert [4*i for i, (word,) in enumerate(addresses) if word == source.ENTRY] == [0x230C1C]
    assert struct.unpack_from(">3I", case.rom, 0x234724) == (0, replay.CALLBACK, 0)
    case.truth = list(struct.unpack_from(">47I", case.rom, source.ROM))
    case.words = list(struct.unpack_from(">47I", image, offset))
    case.raw = list(bound_blob(*payload(GAME / obj, source.FUNCTION), symbols))
    assert case.raw == case.words == case.truth

    live = (GAME.parent / source.SOURCE).read_text()
    start, end = function_span(live, source.FUNCTION)
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        case.fresh = Path(directory)
        with patch.object(source, "SELECTED", live[start:end]):
            case.test_02_all_command_bytes_pairs_late_dispatch_and_aliases()
            case.test_03_original_registry_caller_and_real_release_helper()
            case.test_04_native32_typed_records_callbacks_and_effective_controls()
            case.test_05_fired_fault_prefixes_and_no_payload_reads_on_unrelated_commands()
    print(source.FUNCTION, "47 words and three relocations match directly")
    print(case.receipt)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
