"""Verify the installed owner identity handlers and their shared dispatcher."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import test_game_owner_peer_event_pair_guard_match as pair


def guest(rom, text):
    for name, spec in pair.match.TARGETS.items():
        offset = spec["entry"] - 0x15000000
        programs = [list(struct.unpack_from(">53I", image, start))
                    for image, start in ((rom, spec["rom"]), (text, offset))]
        assert programs[0] == programs[1]
        count = 0
        for command, selector, phase in itertools.product(
                range(256), range(len(pair.TABLES[name][1])), (0, 8)):
            # Exercise all key relations, aliases and callback mutations on
            # release, replacement and representative forwarding commands.
            extra = command in (0, 45, 64, 255)
            patterns = itertools.product(range(6), range(4), range(5), (False, True)) if extra else [
                (command % 6, command % 4, 0, bool(command & 1))]
            for pattern, relation, alias, mutate in patterns:
                case = pair.Case(0xA5000000 | command, pattern, relation, selector,
                                 alias, phase, mutate)
                initial = pair.fixture(case, name)
                expected, calls = pair.reference(initial, case, name)
                for words in programs:
                    machine = pair.PairOracle(words, initial, case, name).run()
                    assert machine.calls == calls, (name, case)
                    assert pair.visible(machine.memory, case) == pair.visible(expected, case), (name, case)
                count += 1
        print(name, count, "cases per MIPS image")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game_18D770.c.o": [(name, 212, 3) for name in pair.TABLES]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    guest(rom, text)
    checks = pair.OwnerPeerEventPairTests()
    checks.test_03_original_parent_registry_and_forwarded_three_arg_abi()
    print("1680 parent dispatch cases")
    source = (GAME / "src/game_18D770.c").read_text()
    bodies = {name: re.search(r"^void "+name+r"\([^;]*?\) \{.*?^}", source, re.M | re.S).group()
              for name in pair.TABLES}
    # Substitute current production bodies for the archived guarded versions.
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp, patch.object(
            pair.match, "selected_body", side_effect=bodies.__getitem__):
        checks.output = Path(tmp)
        checks.test_04_native32_actual_c_and_six_effective_controls()
    print("16128 cases and six negative controls at each of -O0, -O2 and -O3")
