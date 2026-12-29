"""Verify the live actor display scan against retail and the callback model."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_display_scan_match as suite

GAME = ROOT / "conker"
SOURCE = "src/game/generated_58F80.c"
NAME = "func_1502BAD0"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp):
    source = (GAME / SOURCE).read_text()
    start = source.index("Gfx *" + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    declarations = source[source.index("typedef struct ActorDisplay58F80"):start]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJECT}.compact " in line]
    raw = tmp / "owner.o"
    subprocess.run([*cmd[:-2], raw.relative_to(GAME), SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / OBJECT, NAME)
    assert len(code) == len(fitted) == 692 and refs == bindings and len(refs) == 20
    # Keep the original constant register cycle. Sprite tests now match directly.
    guards = {i: pair for i, pair in suite.GUARDS.items() if i not in (0xBC, 0x160)}
    assert len(guards) == 9
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == len(guards)
    for r in rows:
        assert r["filename"] == "generated_58F80" and r["omit"] == "false"
        assert not r["insert_after"] and not r["insert_after_relocations"]
        assert r["expected_relocations"] == r["replacement_relocations"] == "-"
    assert {int(r["offset"], 0): (int(r["expected"], 0), int(r["replacement"], 0))
            for r in rows} == guards
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    rom = (GAME / "conker.us.bin").read_bytes()
    for address, size in ((suite.ENTRY, 692), (0x150195A0, 860), (0x15019CC8, 408),
                          (suite.SPECIAL, 512), (suite.GENERIC, 704)):
        pos = address - 0x15000000 + 0x2D4B0
        offset = elf_slot_offset(elf, address, size)
        assert elf[offset:offset+size] == rom[pos:pos+size]
    for pos in (0x46C48, 0x46D58, 0x47260):
        assert struct.unpack_from(">I", rom, pos)[0] == 0x0C000000 | ((suite.ENTRY >> 2) & 0x3FFFFFF)

    # Reuse the behavioral fixtures with the current body. The historical
    # placeholder digests no longer describe the linked callers or renderers.
    cls = suite.GameActorDisplayScanMatchTests
    compile_candidate = suite.screen.compile_candidate

    def isolated(root, output, name, text):
        return compile_candidate(root, tmp, name, text)

    with patch.object(suite, "source_body", return_value=body), \
            patch.object(suite.screen, "compile_candidate", isolated), \
            patch.object(suite, "GUARDS", guards):
        try:
            cls.setUpClass()
            assert cls.raw == list(bound_blob(code, refs, symbols))
            assert cls.words == cls.retail == list(bound_blob(fitted, bindings, symbols))
            assert suite.guarded(list(struct.unpack(">173I", code))) == list(struct.unpack(">173I", fitted))
            types = "typedef signed char s8; typedef unsigned short u16; typedef struct struct102 struct102;\n"
            cls.fixture = cls.fixture.replace(suite.screen.DECLARATIONS, types + declarations)
            assert declarations in cls.fixture
            for method in (
                "test_closed_register_cycle_and_commutative_branches_only",
                "test_guards_reject_stale_words_and_omissions_do_not_claim_exactness",
                "test_retained_unreachable_id_load_has_no_control_flow_predecessor",
                "test_target_gate_matrix_with_independent_predicate",
                "test_target_signed_view_frame_phase_and_all_slot_lifetimes",
                "test_target_callback_mutations_fresh_state_next_actor_and_retained_followup",
                "test_target_returned_cursor_zero_double_and_redirected_packets",
                "test_target_mixed_full_table_sparse_slots_and_complete_coverage",
                "test_native_all_state_bytes_gates_alpha_boundaries_and_sdk_packets",
                "test_native_all_slots_views_packets_callback_mutations_and_redirect",
            ):
                getattr(cls(method), method)()
            print(f"{cls.cases} guest cases per body, 194123 native cases and 9 guards verified")
        finally:
            cls.doClassCleanups()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir=GAME / "build") as folder:
        verify(Path(folder))
