"""Compare ground contacts, cached damping and the timer caller against retail."""
import csv
import json
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.tests import test_game_record_ground_collision_match as tests


def verify_rebases(case, tmp, raw):
    # Cross the signed LO16 boundary between the two values in the first test.
    obj = tmp / "generated_6B320.c.o.ground_collision.compact"
    for base in (0x80107FFC, 0x80218004):
        symbols = dict(tests.screen.SYMBOLS, D_80098928=base, D_8009892C=base + 4)
        script = tmp / "collision.ld"
        script.write_text("SECTIONS { .text 0x1503ECA0 : { *(.text) } "
                          f".rodata {base:#x} : SUBALIGN(4) {{ *(.rodata) }} }}\n")
        elf = tmp / "collision.elf"
        subprocess.run(["mips-linux-gnu-ld", "-T", script, "-e", tests.screen.FUNCTION,
                        *[f"--defsym={n}={v:#x}" for n, v in symbols.items()], "-o", elf, obj],
                       check=True)
        sections = tests.sections(elf)
        assert sections[".rodata"][1][:8] == struct.pack(">ff", 0.4, 0.8)
        words = list(struct.unpack_from(">134I", sections[".text"][1]))
        expected = list(bound_blob(*raw, symbols, elf_order=True))
        assert words == expected
        case.padded_rebased = list(bound_blob(*case.production, symbols, elf_order=True))
        for velocity in (-8, -4):
            case.compare(tests.fixture(velocity=velocity, symbols=symbols), symbols=symbols,
                         forms=(words, expected, case.padded_rebased))


def verify(tmp):
    case = tests.GameRecordGroundCollisionMatchTests()
    case.out = tmp
    case.root = GAME.parent
    case.before = (GAME / "build/conker.us.elf").read_bytes()
    case.rom = (GAME / "conker.us.bin").read_bytes()
    entry = tests.screen.ENTRY
    name = tests.screen.FUNCTION
    obj = "build/src/game/generated_6B320.c.o"
    raw = compile_literal_slot(tmp, obj, "ground_collision", "D_80098928", (0.4, 0.8), entry, 536)
    case.production = payload(GAME / obj, name)
    assert raw == case.production
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    symbols = {n: fields[1] for _, n, fields, *_ in symbol_rows(case.before)}
    for n, address in tests.screen.SYMBOLS.items():
        assert symbols[n] == address
    assert symbols["D_8009892C"] == symbols["D_80098928"] + 4
    assert tests.audit_layout(GAME / "build/conker.us.elf", GAME)["exact"]
    case.retail = list(struct.unpack_from(">134I", case.rom, tests.screen.ROM))
    case.raw = list(bound_blob(*raw, symbols, elf_order=True))
    pos = tests.elf_slot_offset(case.before, entry, 536)
    type(case)._padded = list(struct.unpack_from(">134I", case.before, pos))
    assert case.raw == case.padded == case.retail
    # The second caller is checked statically. The timer caller runs below.
    start = tests.elf_slot_offset(case.before, 0x1503F2B0, 340)
    assert case.before[start:start+340] == case.rom[0x6C760:0x6C760+340]
    verify_rebases(case, tmp, raw)
    case.test_02_counts_gates_collision_branches_and_reachable_words()
    case.test_03_context_and_height_callback_lifetimes()
    case.test_04_self_alias_cached_damping_and_live_buffer_group()
    case.test_05_empty_and_skipped_unmapped_payloads()
    case.test_11_actual_timer_caller_and_context_wrapper()
    source = (GAME / "src/game/ground_collision.c").read_text()
    with patch.object(tests.screen, "SELECTED", source[source.index("void func_1503ECA0"):]):
        case.test_12_native32_full_count_domain_and_effective_controls()
    for path in sorted(tmp.glob("*.json")):
        print(path.stem, json.loads(path.read_text())["cases" if path.stem != "native" else "cases_per_profile"])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
