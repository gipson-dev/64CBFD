"""Check direct IDO output, constant pools, callers and SDK32 behavior."""
import csv
import itertools
import runpy
import shlex
import struct
import subprocess
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_exponential_1504a2b0_oracle as exp
from tools.tests import game_exponential_1504a2b0_caller as caller
from tools.tests import game_radial_angle_150c16c0_guest as radial
from tools.tests import game_radial_angle_150c16c0_callers as dispatch
from pathlib import Path
import tempfile
from unittest.mock import patch
from tools.tests import game_exponential_1504a2b0_native as exp_native
from tools.tests import game_radial_angle_150c16c0_native as radial_native


def native(tmp):
    # Use the current C bodies with the historical SDK32 fixtures and controls.
    for module, owner, key, run in (
        (exp_native.packet, "77760", "selected", lambda: exp_native.run({})),
        (radial_native.p, "EEB10", "selected_source", radial_native.main),
    ):
        source = (GAME / f"src/game/generated_{owner}.c").read_text()
        with patch.object(module, "OUT", tmp), patch.dict(module.MANIFEST, {key: source}):
            result = run()
            print(owner, list(result["profiles"]), flush=True)


def images(tmp, elf, rom, owner, entry, base, count):
    name = f"func_{entry:08X}"
    obj = f"build/src/game/generated_{owner}.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / (Path(obj).name + ".compact")
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    pools = runpy.run_path(str(Path(__file__).with_name("verify-game-math-pools.py")))
    pools["check_bindings"](str(raw), [])
    code, refs = payload(raw, name)
    refs = {i: [(kind, base if n == ".rodata" else n) for kind, n in rows]
            for i, rows in refs.items()}
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = bound_blob(code, refs, symbols, elf_order=True)
    pos = elf_slot_offset(elf, entry, 4 * count)
    linked = list(struct.unpack_from(f">{count}I", elf, pos))
    retail = list(struct.unpack_from(f">{count}I", rom, entry - 0x15000000 + 0x2D4B0))
    assert words == linked == retail
    return retail, words, linked


def exponential(streams, elf, rom):
    seen = set()
    for value in exp.cases():
        wanted = exp.reference(value)
        for words in streams:
            m = exp.Oracle(words, exp.fixture(), value).run()
            assert m.f[0] == wanted and m.memory == m.initial_mem
            seen.update(m.visits)
    print("Finite cases", len(exp.cases()), "visited", len(seen), flush=True)
    pos = elf_slot_offset(elf, caller.START, 20)
    assert elf[pos:pos+20] == rom[0x779A0:0x779B4]
    with patch.object(exp, "programs", return_value=streams):
        assert caller.run({})["cases"] == 35


def radial_effect(streams, elf, rom):
    seen = set()
    for c in radial.cases():
        models = [radial.check(ws, c) for ws in streams]
        assert all(radial.state(m) == radial.state(models[0]) for m in models)
        seen.update(models[0].visits)
    assert len(seen) == 172
    print("Radial cases", len(radial.cases()), "visited", len(seen), flush=True)
    assert struct.unpack_from(">I", rom, 0x22F4C8)[0] == radial.ENTRY
    assert struct.unpack_from(">I", elf, elf_slot_offset(elf, 0x8008AA08, 4))[0] == radial.ENTRY
    total = calls = 0
    for parent in dispatch.PARENTS:
        pos = elf_slot_offset(elf, parent, 4 * dispatch.PARENTS[parent][0])
        retail = dispatch.original(parent, dispatch.PARENTS[parent][0], rom)
        assert list(struct.unpack_from(f">{len(retail)}I", elf, pos)) == retail
        for seed, slot, mode, count, step, outcome in itertools.product(
                range(2), (0, 255), (0, 7), range(3), (7, -128), range(2)):
            c = radial.Case(seed=seed, phase=8*seed, slot=slot, mode=mode,
                            fcsr=(mode & 1)*2+seed, outcome=outcome,
                            coords=tuple(map(radial.bits, (1.25+seed, -2.5-seed, 3.75+seed))))
            models = [dispatch.Connected(ws, c, parent, count, step, rom).run() for ws in streams]
            for m in models:
                assert m.forwarded == models[0].forwarded and m.calls == models[0].calls
                assert m.observations == models[0].observations and m.memory == models[0].memory
                assert m.r[29] == radial.STACK+c.phase and m.r[16:24] == m.before[16:24]
                for i, args in enumerate(m.forwarded):
                    assert len(args) == 15 and args[1] == i and args[11] == 9 and args[14] == slot
            calls += len(models[0].forwarded)
            total += 1
    print("Registry cases", total, "child calls", calls, flush=True)
    assert (total, calls) == (384, 352)


if __name__ == "__main__":
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        tmp = Path(scratch)
        exponential(images(tmp, elf, rom, "77760", exp.ENTRY, "D_800990A0", 81), elf, rom)
        radial_effect(images(tmp, elf, rom, "EEB10", radial.ENTRY, "D_800A01F0", 174), elf, rom)
        native(tmp)
