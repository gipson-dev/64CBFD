"""Screen fixed-size guard groups by replaying IDO 5.3 passes on Linux.

Run from the checkout with python3 -B scripts/screen-ido-passes.py [func_...].
Output counts for raw instructions and relocation sites against the raw
control with just its ledger edits applied. A zero is a lead for a fresh
Make build, never a matching credit. No production files are written.
"""
import argparse
import concurrent.futures
import csv
import itertools
import os
from pathlib import Path
import shlex
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
sys.path.insert(0, str(ROOT / "tools"))
from rank_guards import signature
from pad_generated_object import parse_object, parse_optional_bool

AS = [" ".join(filter(None, combo)) for combo in itertools.product(
    ("", "-r4600", "-r4000", "-r3000"), ("", "-noxbb", "-aggr_xbb"),
    ("", "-nosymregs", "-no_at_compression", "-no_branch_target"))]
OPT = ["-moremotion", "-docodehoist", "-do_opt_saved_regs", "-no_const_in_reg",
       "-createbb", "-strictIEEE", "-no_r23", "-notail", "-norecur",
       "-nomultibbunroll", "-domtag", "-nordstore", "-noheurAB -nordstore"]
GEN = ["-nooffsetopt", "-notailopt", "-nounsignedconv"]
WRAPPER = r"""#!/bin/bash
set -eu
stage=$(basename "$0")
printf "%s\n" "$@" > "$CAP/$stage.args"
for arg; do
    if [[ -f "$arg" && "$arg" = /tmp/* ]]; then
        cp "$arg" "$CAP/$stage-$(basename "$arg")"
    fi
done
exec "$0.orig" "$@"
"""


def setup(folder):
    for name in "cc acpp cfe copt ujoin uld umerge usplit err.english.cc uopt ugen as1".split():
        wrapped = name in ("as1", "ugen", "uopt")
        shutil.copy2(ROOT / "ido/ido5.3_recomp" / name, folder / (name + ".orig" if wrapped else name))
        if wrapped:
            (folder / name).write_text(WRAPPER)
            (folder / name).chmod(0o700)


def run(args, folder, **kwargs):
    subprocess.run(args, cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                   check=True, **kwargs)


def body(obj, name):
    code, functions, refs = parse_object(obj)
    start = functions[name]["value"]
    end = start + functions[name]["size"]
    return [(int.from_bytes(code[i:i+4], "big"), tuple(refs.get(i, ()))) for i in range(start, end, 4)]


def screen(base, job):
    name, command, rows = job
    with tempfile.TemporaryDirectory(dir=base) as tmp:
        folder = Path(tmp)
        obj = folder / "trial.o"
        run([base / "cc", *command[:-3], "-o", obj, command[-1]], GAME, env=dict(os.environ, CAP=tmp))
        original = obj.read_bytes()
        run(["../ido/ido5.3_recomp/cc", *command[:-3], "-o", obj, command[-1]], GAME)
        # Different driver paths and invocation times are recorded in .mdebug.
        # Compare all other sections here and require exact full replay below.
        captured = folder / "control.o"
        captured.write_bytes(original)
        def contents(path):
            return {k: v[1] for k, v in sections(path).items() if k != ".mdebug"}
        assert contents(obj) == contents(captured), name
        target = body(obj, name)
        for row in rows:
            offset = int(row["offset"], 0)
            assert offset % 4 == 0
            for side in ("expected", "replacement"):
                word, refs = signature(row, side)
                value = word, refs or ()
                if side == "expected":
                    assert target[offset // 4] == value, (name, offset)
                else:
                    target[offset // 4] = value

        def params(stage):
            return (folder / (stage + ".args")).read_text().splitlines()

        def saved(stage, arg):
            return folder / (stage + "-" + Path(arg).name)

        def assemble(binary, flags):
            run([base / "as1.orig", *asm[:-5], *flags.split(), binary,
                 "-o", obj, "-t", "symbols"], folder)

        def score():
            return sum(a != b for a, b in itertools.zip_longest(target, body(obj, name)))

        asm = params("as1")
        assert asm[-4] == "-o" and asm[-2] == "-t" and Path(asm[-3]) == obj
        scores = {}
        for flag in AS:
            shutil.copyfile(saved("as1", asm[-1]), folder / "symbols")
            assemble(saved("as1", asm[-5]), flag)
            if not flag:
                assert obj.read_bytes() == original, name
            scores[flag or "control"] = score()
        if (folder / "uopt.args").exists():
            opt, gen = params("uopt"), params("ugen")
            assert opt[-3] == "-t" and gen[-6::2] == ["-o", "-t", "-temp"]
            assert opt[-4] == gen[-7] and gen[-5] == asm[-5]
            for flag in ["", *OPT, *GEN]:
                shutil.copyfile(saved("uopt", opt[-2]), folder / "symbols")
                run([base / "uopt.orig", *opt[:-5], *(flag.split() if flag in OPT else []),
                     saved("uopt", opt[-5]), "opt", "-t", "symbols", "temp"], folder)
                run([base / "ugen.orig", *gen[:-7], *(flag.split() if flag in GEN else []),
                     "opt", "-o", "binary", "-t", "symbols", "-temp", "scratch"], folder)
                assemble("binary", "")
                if not flag:
                    assert obj.read_bytes() == original, name
                else:
                    scores[flag] = score()
        return name, scores


def jobs(selected, all_fixed=False):
    profiles = {}
    with (ROOT / "DOCS/WORKING_NOTES/5364-compiler-profile-screen-20270101.csv").open() as stream:
        for row in csv.DictReader(stream):
            if row["profile"] == "control":
                profiles[row["function"]] = row["source"], int(row["compile_index"])
    with (ROOT / "DOCS/WORKING_NOTES/5418-large-ido-profiles-20270101.csv").open() as stream:
        for row in csv.DictReader(stream):
            profiles[row["function"]] = row["source"], int(row["compile_index"])
    profiles["func_15169070"] = "src/game_1944C0.c", 0
    profiles["func_1500E5C0"] = "src/game_3BA70.c", 0
    profiles["func_1505DADC"] = "src/game_83300.c", 0
    profiles["func_150C5568"] = "src/game/generated_F2820.c", 1
    groups = {}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        for row in csv.DictReader(stream):
            groups.setdefault(row["function"], []).append(row)
    groups = {name: rows for name, rows in groups.items()
              if (name in selected if selected else all_fixed or len(rows) <= 12)
              and all(not parse_optional_bool(r["omit"]) and not r["insert_after"] for r in rows)}
    if set(selected) - groups.keys():
        raise ValueError("Expected a guarded function without length edits")
    if not groups:
        return
    targets = set()
    for rows in groups.values():
        unit = rows[0]["filename"]
        folder = "game/" if unit.startswith("generated_") else ""
        if unit.startswith("gu"):
            folder = "libultra/gu/"
        if unit == "initialize":
            folder = "libultra/os/"
        targets.add(f"build/src/{folder}{unit}.c.o")
    plan = subprocess.check_output(["make", "-Bn", *sorted(targets)], cwd=GAME, text=True)
    commands = {}
    for line in plan.splitlines():
        for part in line.split(" && "):
            if "/cc -c " in part and " -o " in part:
                args = shlex.split(part)
                assert args[-3] == "-o" and args[0].endswith("/cc")
                commands.setdefault(args[-1].removeprefix("build/"), []).append(args[1:])
    for name in sorted(groups):
        if name not in profiles:
            raise ValueError(f"Qualify a source and compile index for {name} first")
        source, index = profiles[name]
        command = commands[source][index].copy()
        command[-1] = source
        yield name, command, groups[name]


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("-j", type=int, default=5)
    parser.add_argument("--all-fixed", action="store_true",
                        help="include all fixed-size groups with qualified owner profiles")
    args = parser.parse_args()
    if args.all_fixed and args.functions:
        parser.error("choose --all-fixed or a list of functions")
    queue = list(jobs(args.functions, args.all_fixed))
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        base = Path(tmp)
        setup(base)
        with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
            results = list(pool.map(lambda job: screen(base, job), queue))
    fields = ["control", *AS[1:], *OPT, *GEN]
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow(["function", *fields])
    for name, scores in results:
        writer.writerow([name, *(scores.get(field, "") for field in fields)])
