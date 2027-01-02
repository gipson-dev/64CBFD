"""Check live IDO and native definitions of the paired resource callbacks."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_owned_resource_cleanup as cleanup
from tools.tests import test_game_actor_resource_retirement as retirement
from tools.tests.test_game_projected_packet_draw import native_command

UNIT = "src/game/generated_12DAB0.c"
OBJECT = "build/" + UNIT + ".o"
CASES = [(retirement, retirement.ActorResourceRetirementTests, 46, 7),
         (cleanup, cleanup.ActorOwnedResourceCleanupTests, 40, 6)]


def native(tmp, text, fixture):
    # Use the current unit's declarations in both TUs for the nested handle.
    name = fixture.source.FUNCTION
    start = text.index("void " + name + "(")
    function = text[start:text.index("\n}", start) + 2]
    types = cleanup.native_types() + "#include <stddef.h>\n"
    types += text[text.index("extern void func_1513CAA0"):text.index("extern struct127")]
    harness = fixture.native_harness()
    if fixture is retirement:
        prefix = fixture.native_types()
        assert harness.startswith(prefix)
        harness = types + harness[len(prefix):].replace("actor.handle1A0", "actor.state.handle1A0")
        for field in ("resources", "handle1A0"):
            harness = harness.replace("101090," + field + ")", "101090,state." + field + ")")
    body, driver = tmp / "body.c", tmp / "driver.c"
    body.write_text(types + function + "\n")
    driver.write_text(harness)
    exe = tmp / "check"
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), "-fno-strict-aliasing", body, driver, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)


def check(tmp, source, ledger, raw, fitted):
    text = source.read_text()
    with ledger.open() as stream:
        guards = {r["function"] for r in csv.DictReader(stream)}
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    rom = (GAME / "conker.us.bin").read_bytes()
    for fixture, case, size, calls in CASES:
        name = fixture.source.FUNCTION
        assert name not in guards and symbols[name] == fixture.source.ENTRY
        truth = struct.unpack_from(f">{size}I", rom, fixture.source.ROM)
        table, fallback = ((0x80089EF8, retirement.source.FINISH) if fixture is retirement
                           else (0x80089F2C, cleanup.source.DESTROY))
        pair = struct.unpack_from(">II", elf, elf_slot_offset(elf, table, 8))
        assert pair == (fallback, symbols[name]), (name, pair)
        for obj in (fitted, raw):
            data, refs = payload(obj, name)
            assert len(refs) == calls and len(data) == size * 4
            words = tuple(bound_blob(data, refs, symbols, elf_order=True))
            assert words == truth, (name, obj)
        native(tmp, text, fixture)
        # Reuse the guest oracles without their historical checkout setup.
        test = case()
        test.out, test.rom, test.truth, test.words = tmp, rom, truth, words
        for prefix in ("test_01_", "test_05_", "test_06_"):
            method, = [n for n in dir(case) if n.startswith(prefix)]
            getattr(test, method)()
        print(name, size, "direct words", json.loads((tmp / "fault-prefixes.json").read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    plan = subprocess.run(["make", "-Bn", OBJECT], cwd=GAME, check=True,
                          capture_output=True, text=True).stdout
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + UNIT)]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw = tmp / "raw.o"
        subprocess.run([*command[:-2], raw, UNIT], cwd=GAME, check=True)
        check(tmp, GAME / UNIT, GAME / "retail_word_patches.us.csv", raw, GAME / OBJECT)
