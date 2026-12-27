"""Verify the unguarded actor part renderer against retail and SDK32."""
from pathlib import Path
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_renderer_connected as connected
from tools.tests import test_game_actor_renderer_native32 as sdk
from tools.tests import test_game_actor_renderer_recovery as guest

OWNER = "src/game/generated_58F80.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_1502CCFC"


def native(tmp):
    source = (GAME / OWNER).read_text()
    start = source.index("/* Part masks use")
    body = source[start:source.index("#undef ACTOR_PART_BIT", start)]
    test = sdk.GameActorRendererNative32Tests()
    test.root, test.out = GAME.parent, tmp
    test.records = sdk.native.vectors()
    assert len(test.records) == 330
    for opt in ("-O0", "-O2", "-O3"):
        result, detail = test.execute("parts", body, opt)
        assert result == 0, detail
    with patch.object(sdk.native.matching, "SELECTED", body):
        test.test_03_fresh_effective_complete_native_controls()
    print("330 SDK32 cases per profile, four controls", flush=True)


def verify(tmp):
    check_compiler({OBJ: [(NAME, 2128, 47)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    raw = list(bound_blob(*payload(GAME / OBJ, NAME), guest.S))
    offset = elf_slot_offset(elf, 0x1502CCFC, 2128)
    linked = list(struct.unpack_from(">532I", elf, offset))
    retail = list(struct.unpack_from(">532I", rom, 0x5A1AC))
    assert raw == linked == retail
    # The fixture predates the typed lighting buffer and pointer table.
    # Update only the stub interface. It still records all fourteen arguments.
    declarations = sdk.native.matching.recovery.DECLARATIONS.replace(
        "s32, s32, s32, s32, s32, s32, s32,\n    u8 *, u8 *, s32, u8 *, s32, u8 *);",
        "s32, s32, s32, s32, s32, u8 *, s32,\n    u8 *, u8 *, s32, u8 *, s32, u8 **);")
    fixture = sdk.native.FIXTURE.replace("s32 scalar,s32 state", "u8 *scalar,s32 state")
    fixture = fixture.replace("s32 mode,u8 *data)", "s32 mode,u8 **data)")
    with patch.object(sdk.native.matching.recovery, "DECLARATIONS", declarations), \
            patch.object(sdk.native, "FIXTURE", fixture):
        native(tmp)

    def receipt(label, **values):
        print(label, values.get("cases"), flush=True)

    test = guest.GameActorRendererRecoveryTests()
    test.retail, test.raw, test.mode_raw = retail, raw, linked
    test.coverage = set()
    test.receipt = receipt
    test.test_01_complete_graphics_modes_colors_and_lighting()
    test.test_02_early_returns_live_masks_and_shift_boundaries()
    test.test_03_callback_mutations_and_captured_lifetimes()
    test.test_03b_lighting_force_flag_and_identity_boundaries()
    assert test.coverage == set(range(0x1502CCFC, 0x1502D54C, 4))
    print("visited", len(test.coverage), flush=True)

    chain = connected.chain
    suite = connected.GameActorRendererConnectedTests()
    suite.bodies, suite.data = chain.load_helpers(GAME.parent)
    color = suite.bodies[chain.COLOR]
    start = elf_slot_offset(elf, chain.COLOR, len(color) * 4)
    assert list(struct.unpack_from(f">{len(color)}I", elf, start)) == color
    suite.retail, suite.raw, suite.fitted = retail, raw, linked
    suite.coverage = set()
    suite.receipt = receipt
    # The old candidate needed return-PC translation. The direct match must
    # agree at the actual return addresses without any adjustment.
    with patch.object(chain, "return_map", return_value=None):
        suite.test_03_complete_dispatch_RGB_shading_renderer_and_both_matrix_chains()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
