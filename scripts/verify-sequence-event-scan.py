"""Recompile the live sequence scan and exercise its caller and provider contracts."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.experiments import game_sequence_event_scan as scan
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_sequence_event_scan_native as native
from tools.tests import game_sequence_event_scan_oracle as model
from tools.tests import game_sequence_record_setup_oracle as setup
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_sequence_event_scan import controls

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
SOURCE = "src/game/generated_49D30.c"


def verify_guest(words, caller):
    seen, fired = set(), set()
    scans = calls = setups = 0
    for fixture in model.cases():
        ref = model.Reference(*fixture).run()
        for phase in (0, 8):
            run = model.EventOracle(words, *fixture, phase).run()
            assert model.public(run.memory) == model.public(ref.memory)
            assert run.calls == ref.calls and run.fired == ref.fired
            assert run.r[29] == model.STACK + phase
            seen.update(run.visits)
            fired.update(run.fired)
            scans += 1
    assert set(range(scan.ENTRY, scan.ENTRY + 876, 4)) <= seen and len(fired) == 5
    for fixture in setup.cases():
        ref = setup.Reference(*fixture).run()
        for phase in (0, 8):
            run = setup.SetupOracle(caller, *fixture, ref.allocations, phase).run()
            assert setup.public(run.memory) == setup.public(ref.memory)
            assert run.calls == ref.calls and run.provider.snapshots == ref.snapshots
            assert run.provider.fired == ref.fired
            calls += sum(target == scan.ENTRY for target, args in run.calls)
            setups += 1
    assert calls > 0
    print(scans, "scans,", setups, "setup runs,", calls, "scan calls", flush=True)


def verify_native(folder):
    text = (GAME / SOURCE).read_text()
    start = text.index("void func_1501DAAC(s32 slot) {")
    body = text[start:text.index("\n}", start) + 2]
    harness = folder / "caller.c"
    harness.write_text(native.program())
    mutants = controls(body)
    # Adapt pointer-based mutations to the current indexed scan.
    mutants["stale_count"] = mutants["stale_count"].replace(
        "*count", "D_800C363A[slot]").replace("index < D_800C363A[slot]", "index < cachedCount")
    mutants["stale_commands"] = mutants["stale_commands"].replace(
        "*record", "D_800C3688[slot][index]")
    del mutants["unsigned_index"]  # Would exceed the biased native palette.
    assert len(mutants) == 7
    tests = [(opt, body, False) for opt in ("-O0", "-O2", "-O3")]
    for name, mutant in mutants.items():
        assert mutant != body, name
        tests.append(("-O2", mutant, name))
    for opt, variant, control in tests:
        unit = folder / "scan.c"
        unit.write_text(native.BODY_HEADER + variant + "\n")
        exe = folder / "scan"
        subprocess.run([*native_command(opt), "-mstackrealign", "-malign-double",
                        "-fno-strict-aliasing", unit, harness, "-o", exe], cwd=ROOT, check=True)
        rc = subprocess.run([exe], timeout=120).returncode
        assert rc in ((21, 22) if control else (0,)), (opt, control, rc)
    print(len(list(native.cases())), "native cases per profile, seven controls rejected")


def verify(folder):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and obj + ".compact " in line]
    raw = folder / "raw.o"
    assert command[-2:] == [obj + ".compact", SOURCE]
    command[-2] = str(raw)
    subprocess.run(command, cwd=GAME, check=True)
    data, refs = payload(raw, scan.FUNCTION)
    assert len(data) == 876 and len(refs) == 38
    assert (data, refs) == payload(GAME / obj, scan.FUNCTION)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == scan.FUNCTION for row in csv.DictReader(stream))
    elf = GAME / "build/conker.us.elf"
    symbols = {n: v[1] for _, n, v, _ in symbol_rows(elf.read_bytes()) if n}
    base, code = sections(elf)[".game"]
    rom = (GAME / "conker.us.bin").read_bytes()
    words = bound_blob(data, refs, symbols)
    assert words == list(struct.unpack_from(">219I", code, scan.ENTRY - base))
    assert words == list(struct.unpack_from(">219I", rom, scan.ROM))
    caller = list(struct.unpack_from(">473I", code, 0x1501D348 - base))
    assert caller == list(struct.unpack_from(">473I", rom, scan.ROM - 473 * 4))
    verify_guest(words, caller)
    verify_native(folder)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
