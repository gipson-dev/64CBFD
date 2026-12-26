"""Verify the owner effect factory directly from C and the retail image."""
from pathlib import Path
import json
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools import check_record_display_list_renderer_151582c8_pool as gate
from tools.tests import test_game_owner_effect_record_factory_match as tests

OBJ = "build/src/game/generated_185560.c.o"
NAME = "func_15158BD0"


def native(tmp, selected):
    flag = "record->enabled |= 1"
    assert selected.count(flag) == 1
    # Adapt the old mutation targets to the bit-setting form in the current body.
    old = "record->enabled = 1"
    with patch.object(tests.candidate, "SELECTED", selected.replace(flag, old)):
        variants = tests.controls()
    variants = {name: value.replace(old, flag) for name, value in variants.items()}
    variants["wrong-enable"] = selected.replace(flag, "record->enabled |= 2")
    assert len(set(variants.values())) == 14 and selected not in variants.values()
    with patch.object(tests.match, "BUILD", tmp):
        for opt in ("-O0", "-O2", "-O3"):
            tests.run_native("positive" + opt, selected, opt, True)
        for name, variant in variants.items():
            tests.run_native(name, variant, "-O2", False)
    print("Native profiles passed and 14 mutations rejected")


def check_pool(raw, tmp):
    assert gate.verify(raw)["complete_owner_functions"] == 37
    data = raw.read_bytes()
    sections, _ = gate._sections(data)
    offsets = {name: section[4] for _, name, section in sections}
    _, functions, _ = gate.parse_object(raw)
    mutations = [(".text", 0, "Complete owner text"),
                 (".text", functions[NAME]["value"] + 0x5C, "Complete owner text"),
                 (".rodata", 0, "Literal bits"), (".rel.text", 0, "Owner relocations")]
    changed = tmp / "changed.o"
    for section, pos, reason in mutations:
        i = offsets[section] + pos
        changed.write_bytes(data[:i] + bytes([data[i] ^ 1]) + data[i + 1:])
        try:
            gate.verify(changed)
        except ValueError as exc:
            assert reason in str(exc), exc
        else:
            raise AssertionError((section, pos))
    print("Rejected mutations to the factory, neighbor, literals and relocations")


def verify(tmp):
    check_compiler({OBJ: [(NAME, 260, 3)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_text()
    start = source.index("OwnerEffectRecord15158BD0 *func_15158BD0(")
    selected = source[start:source.index("\n}", start) + 2]
    check_pool(raw, tmp)
    linked, symbols = tests.link_owner(GAME.parent, tmp, raw, tests.candidate.OWNER)
    case = tests.GameOwnerEffectRecordFactoryMatchTests()
    case.output = tmp
    case.natural = list(struct.unpack_from(">65I", linked, symbols[NAME]["value"]))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    case.retail = list(struct.unpack_from(">65I", rom, tests.match.ROM))
    at = elf_slot_offset(elf, tests.match.ENTRY, 260)
    assert case.retail == case.natural == list(struct.unpack_from(">65I", elf, at))
    native(tmp, selected)
    case.test_02_guest_all_paths_record_bytes_and_all_words()
    case.test_04_callers_and_fault_boundaries()
    for position in tests.match.registry_evidence(GAME.parent)["direct_jal_calls"]:
        offset = int(position, 16)
        pc = 0x15000000 + offset - 0x2D4B0
        at = elf_slot_offset(elf, pc, 8)
        assert elf[at:at + 8] == rom[offset:offset + 8]
    for name in ("guest-contract", "callers-and-faults"):
        print(json.loads((tmp / (name + ".json")).read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
