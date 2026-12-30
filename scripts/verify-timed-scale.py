"""Verify the timed scale callback without the historical guard packet."""
import json
from pathlib import Path
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import function_span
from tools.tests import test_game_timed_scale_callback_151b5e94_match as replay


def main():
    source = "src/game/generated_1E30A0.c"
    obj = "build/" + source + ".o"
    name = replay.match.FUNCTION
    check_compiler({obj: [(name, 312, 13)]})
    case = replay.TimedScaleTests()
    case.rom = (GAME / "conker.us.bin").read_bytes()
    case.truth = list(struct.unpack_from(">78I", case.rom, replay.match.ROM))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = elf_slot_offset(elf, replay.match.ENTRY, 312)
    case.fitted = list(struct.unpack_from(">78I", elf, offset))
    case.raw = list(bound_blob(*payload(GAME / obj, name), replay.guest.symbols()))
    assert case.raw == case.truth == case.fitted

    text = (GAME / source).read_text()
    start, end = function_span(text, name)
    live = text[start:end]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory, patch.object(
        replay.match, "SELECTED", live
    ):
        case.out = Path(directory)
        # Preserve the old early-read mutation after separating wave and result.
        controls = replay.controls()
        controls["early_base"] = live.replace(
            "wave = sinf(state[0]);", "f32 saved = state[1];\n        wave = sinf(state[0]);"
        ).replace("(wave * (D_800AA440 * state[1])) + state[1]",
                  "(wave * (D_800AA440 * saved)) + saved")
        assert len(controls) == 12 and all(code != live for code in controls.values())
        with patch.object(replay, "controls", return_value=controls):
            case.test_02_guest_thresholds_post_sound_and_sine_reloads()
            case.test_03_aliases_saved_pointer_and_fault_prefixes()
            case.test_04_actual_caller_and_forwarded_status()
            case.test_05_connected_retail_math_move_status_and_sound_adapter()
            case.test_08_native32_profiles_typed_sound_and_canaries()
        for path in sorted(case.out.glob("*.json")):
            print(path.stem, json.loads(path.read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
