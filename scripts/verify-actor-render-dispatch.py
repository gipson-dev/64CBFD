"""Verify direct actor render dispatch, its caller and its stack-sensitive behavior."""
from pathlib import Path
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_render_dispatch_recovery as recovery
from tools.tests import test_game_actor_render_dispatch_match as match
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_58F80.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_1502C974"


def native(test):
    source = (GAME / OWNER).read_text()
    start = source.index("/* SLLV masks the view")
    body = source[start:source.index("#undef ACTOR_VIEW_BIT", start)]

    def run_host(main):
        # Adapt the fixture's byte-backed actor to the current helper declarations.
        prefix = "struct struct127;\n"
        code = prefix + test.fixture.replace("s32 func_150229E4(u8 *actor)",
                                             "s32 func_150229E4(struct struct127 *actor)")
        code += "\nstatic int run(void) {\n" + main + "\nreturn 0;\n}\n"
        code += START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
        path = test.out / "dispatch.c"
        exe = test.out / "dispatch"

        def execute(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert execute(code, opt) == 0
        for old, new in [("alpha < 255", "alpha < 254"), ("if (overflow)", "if (!overflow)")]:
            assert old in body and execute(code.replace(old, new), "-O2") == 1

    test.run_host = run_host
    with patch.object(recovery.screen, "SELECTED", "typedef u8 ActorDisplay58F80;\n" + body):
        test.test_07_actual_native32_complete_C()


def verify(tmp):
    check_compiler({OBJ: [(NAME, 704, 28)]})
    test = recovery.GameActorRenderDispatchRecoveryTests()
    test.root, test.out = GAME.parent, tmp
    test.elf = (GAME / "build/conker.us.elf").read_bytes()
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.retail = list(struct.unpack_from(">176I", test.rom, 0x59E24))
    start = recovery.elf_slot_offset(test.elf, 0x1502C974, 704)
    test.layout = list(struct.unpack_from(">176I", test.elf, start))
    test.raw = list(bound_blob(*payload(GAME / OBJ, NAME), recovery.S))
    assert test.raw == test.layout == test.retail
    test.current = test.raw
    test.coverage = set()
    test.receipt = lambda label, **data: print(label, data.get("cases", data.get("verified_prefixes")), flush=True)
    native(test)
    test.test_01_full_semantic_paths_and_signed_boundaries()
    test.test_02_all_factor_bytes_and_cursor_limits()
    test.test_03_callback_sensitive_reload_order()
    test.test_04_actual_banked_alternate_and_distance_connections()
    assert [i for i in range(176) if 0x1502C974 + 4*i not in test.coverage] == [171]
    suite = match.GameActorRenderDispatchMatchTests
    suite.test_11_private_aliases_and_actual_pointer_homes(test)
    suite.test_12_full_verified_private_and_public_fault_prefixes(test)
    suite.test_15_complete_actual_banked_parent_caller(test)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
