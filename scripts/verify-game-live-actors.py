"""Verify live IDO group actor walk and the caller that reloads its group."""
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_group_live_actor_match as actors

NAME = "func_150228E4"
SOURCE = "src/game/generated_49D30.c"


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "actors.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return data

    case = actors.GroupLiveActorMatchTests()
    case.out = tmp
    case.receipt = {}
    case.truth = list(struct.unpack(">45I", retail(actors.ENTRY, 180)))
    for label, path in [("raw", raw), ("words", GAME / obj)]:
        code, refs = payload(path, NAME)
        assert len(code) == 180 and len(refs) == 7
        assert (code, refs) == payload(raw, NAME)
        words = list(bound_blob(code, refs, symbols))
        assert words == case.truth
        setattr(case, label, words)

    source = (GAME / SOURCE).read_text()
    start = source.index("void func_150228E4(s32 group) {")
    body = source[start:source.index("\n}", start) + 2]
    with patch.object(actors, "selected", body):
        case.test_03_SDK_native32_profiles_and_effective_negatives()
    case.test_02_guest_live_count_rows_and_all_instruction_paths()

    # Qualify the actual parent in the current ELF and execute its conditional
    # call through the stack reload for the next group operation.
    parent = retail(0x1501EA18, 544)
    window = list(struct.unpack_from(">9I", parent, 0x1501EB60 - 0x1501EA18))
    assert (window[5], window[7]) == (0x0D408A39, 0x0D4089EF)
    vectors = itertools.product((0, 1, 0xFFFFFFFF), (0, 1, 5), (0, 1, 31, 64, 65), (0, 8), (0, 1))
    for number, (group, total, mode, phase, mask) in enumerate(vectors, 1):
        memory = actors.fixture(group, total, 5, 0)
        actors.put(memory, 0x800C365A + group, mask, 1)
        model = actors.WindowOracle(window, case.raw, memory, group, mode, phase)
        with case.assertRaises(actors.WindowBoundary):
            model.run()
        calls = [args for target, args in model.calls if target == actors.ENTRY]
        assert calls == ([] if mask else [(group,)])
        changed = any(target == actors.HELPER for target, _ in model.calls) and mode & 64
        assert model.calls[-1] == (0x150227BC, ((group ^ 1) if changed else group,))
    print(case.receipt, "caller cases", number)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
