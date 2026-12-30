"""Verify the double-quad initializer against the retail US build."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_double_quad_effect_oracle as oracle
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

GAME = ROOT / "conker"
UNIT = "src/game/generated_193430.c"
OBJ = "build/" + UNIT + ".o"
NAME = oracle.F
RAW = (0x24190001, 0xA459009E, 0x8FA20038, 0x8FA40028, 0x8FA5002C, 0x8FA60030)
FITTED = (*RAW[2:], RAW[0], 0xA519009E)


def images(folder):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJ}.compact " in line]
    raw = folder / "selected-final.o"
    subprocess.run([*cmd[:-2], raw.relative_to(GAME), UNIT], cwd=GAME, check=True)
    fitted = folder / "qualified-padded.o"
    fitted.write_bytes((GAME / OBJ).read_bytes())
    asm = (GAME / "asm/193430.s").read_text().split("glabel " + NAME + "\n")[1]
    asm = asm.split("endlabel " + NAME)[0]
    original = folder / ("original-" + NAME + ".o")
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-I", GAME / "include",
                    "-o", original, "-"], check=True, text=True,
                   input='.include "macro.inc"\n.set noat\n.set noreorder\n.section .text\n'
                         f'glabel {NAME}\n{asm}.size {NAME}, . - {NAME}\n')
    code, refs = oracle.source.payload(raw)
    target, sites = oracle.source.payload(fitted)
    assert (target, sites) == oracle.source.payload(original)
    assert len(code) == len(target) == 236 and refs == sites == oracle.source.ORIGINAL_BINDINGS
    assert code[0x8C:0xA4] == struct.pack(">6I", *RAW)
    assert code[:0x8C] + struct.pack(">6I", *FITTED) + code[0xA4:] == target
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [(int(r["offset"], 0), int(r["expected"], 0), int(r["replacement"], 0))
            for r in rows] == [(0x8C + 4*i, a, b) for i, (a, b) in enumerate(zip(RAW, FITTED))]
    for r in rows:
        assert r["filename"] == "generated_193430" and r["omit"] == "false"
        assert r["expected_relocations"] == r["replacement_relocations"] == "-"
        assert not r["insert_after"] and not r["insert_after_relocations"]
    programs = [oracle.linked(obj, "check-" + str(i))
                for i, obj in enumerate((original, fitted, raw))]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = elf_slot_offset(elf, oracle.ENTRY, 236)
    rom = (GAME / "conker.us.bin").read_bytes()[0x1935C8:0x1936B4]
    assert struct.pack(">59I", *programs[0]) == rom == elf[offset:offset+236]
    assert programs[0] == programs[1]
    return programs


def retail_order(events, phase):
    # The raw store uses the allocator result in v0 before the lifetime
    # load reuses it. Retail uses the copy in t0 after four stack loads.
    flag = ("W", oracle.OUTPUT + 0x9E, 2, 1)
    if flag not in events:
        return events
    i = events.index(flag)
    loads = [("R", oracle.STACK + phase + n, 4) for n in (24, 8, 12, 16)]
    if [e[:3] for e in events[i-4:i]] == loads:
        return events
    assert [e[:3] for e in events[i+1:i+5]] == loads
    return events[:i] + events[i+1:i+5] + [flag] + events[i+5:]


def guest(programs):
    observe = oracle.observable

    def ordered(machine):
        result = list(observe(machine))
        result[2:4] = [retail_order(events, machine.case.phase) for events in result[2:4]]
        return result

    helper = oracle.origin_code()
    cases = list(oracle.cases())
    visited = set()
    for case in cases:
        initial = oracle.fixture(case)
        runs = [oracle.Oracle(w, initial, case, connected=helper).run() for w in programs]
        for run in runs:
            oracle.check(run, initial, case)
        visited.update(runs[0].visits)
        assert oracle.state(runs[0]) == oracle.state(runs[1])
        assert observe(runs[0]) == tuple(ordered(runs[2]))
    assert set(range(oracle.ENTRY, oracle.ENTRY+236, 4)) <= visited
    # Stack reads can fault in a different order before fitting. Require
    # exact access prefixes for the installed program, including delay slots.
    cuts = 0
    for case in (oracle.Case(outcome=False), oracle.Case(), oracle.Case(effect=3, phase=8)):
        initial = oracle.fixture(case)
        normal = oracle.Oracle(programs[0], initial, case, connected=helper).run()
        for cut in range(normal.all_accesses):
            pair = []
            for words in programs[:2]:
                run = oracle.Oracle(words, initial, case, connected=helper)
                run.cut = cut
                try:
                    run.run()
                except oracle.faults.AccessBoundary:
                    pair.append(oracle.state(run))
                else:
                    raise AssertionError("Missed access boundary")
            assert pair[0] == pair[1]
            cuts += 1
    with patch.object(oracle, "observable", ordered):
        callers = oracle.caller_suite()
    print(len(cases), "guest cases,", cuts, "access prefixes,", callers["cases"], "caller cases")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start)+2]
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp, \
            patch.object(oracle, "o", Path(tmp)), patch.object(oracle.source, "SELECTED", body):
        guest(images(Path(tmp)))
        controls = oracle.compiled_controls()
        native = oracle.native_suite()
        assert controls["count"] == native["negative_controls"] == 14
        print(native["cases_per_profile"], "native cases per profile, 14 IDO and native controls")
