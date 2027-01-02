"""Screen guard groups by replaying IDO 5.3 passes on Linux.

Run from the checkout with python3 -B scripts/screen-ido-passes.py [func_...].
Output counts for raw instructions and relocation sites against the raw
control with just its ledger edits applied. A zero is a lead for a fresh
Make build, never a matching credit. No production files are written.
Fixed groups use positional mismatch counts. Groups with length edits
use edit distance and signed raw minus target word count (distance:delta).
--rank-length-edits compares positional differences at the target length.
Positive modifying_saved values indicate possible guard reductions. Positive
distance_saved values indicate fewer word edits against the target. Repeated
function rows represent distinct outputs of the same trials.
"""
import argparse
import concurrent.futures
import csv
import itertools
import os
from pathlib import Path
import runpy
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
ASSEMBLER_EXTRA = [""] + [
    " ".join(filter(None, pair)) for pair in itertools.product(
        ("-nopeep", "-nobopt", "-no_lui_opts", "-no_const_opts", "-no_div_rem_opts", "-noswpipe"),
        ("", "-noxbb", "-nosymregs", "-no_at_compression"))
]
ALLOCATION = [
    "-nogenvreg", "-noprecolor", "-norlodrstropt", "-doassoc", "-docopy",
    "-noprecolor -nordstore",
    *(f"-rege {n}" for n in range(1, 10)),
    *(f"-regr {n}" for n in (1, 2, 4, 6, 8, 10, 12, 14, 16)),
]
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


def edit_score(target):
    """Unit-cost word edits, treating relocation lists as part of each word."""
    if not target:
        return len
    matches = {}
    for i, token in enumerate(target):
        matches[token] = matches.get(token, 0) | (1 << i)
    high = 1 << (len(target) - 1)

    def distance(raw):
        # Myers bit-vector recurrence for global edit distance.
        positive, negative, score = -1, 0, len(target)
        for token in raw:
            equal = matches.get(token, 0)
            vertical = equal | negative
            horizontal = (((equal & positive) + positive) ^ positive) | equal
            plus = negative | ~(horizontal | positive)
            minus = positive & horizontal
            score += bool(plus & high) - bool(minus & high)
            plus = (plus << 1) | 1
            minus <<= 1
            positive = minus | ~(vertical | plus)
            negative = plus & vertical
        return score

    return distance


def edited_body(raw, rows, name):
    target = []
    cursor = 0
    for row in sorted(rows, key=lambda r: int(r["offset"], 0)):
        offset = int(row["offset"], 0)
        pos, rem = divmod(offset, 4)
        assert not rem and cursor <= pos < len(raw), (name, offset)
        target.extend(raw[cursor:pos])
        word, refs = signature(row, "expected")
        assert raw[pos][0] == word, (name, offset)
        if refs is not None:
            assert raw[pos][1] == refs, (name, offset)
        cursor = pos + 1
        if parse_optional_bool(row["omit"]):
            assert not row["insert_after"]
            continue
        for field in ("replacement", "insert_after"):
            if row[field]:
                word, refs = signature(row, field)
                if field == "replacement" and refs is None:
                    refs = raw[pos][1]
                target.append((word, refs or ()))
    target.extend(raw[cursor:])
    return target


def has_length_edits(rows):
    return any(parse_optional_bool(r["omit"]) or r["insert_after"] for r in rows)


def removable_offsets(control, trial, rows, name):
    """Return raw byte offsets removable without changing any other row.

    None indicates an incompatible edit. An empty tuple means no reduction.
    Preserve rows that also insert or omit words, even for net-zero shifts.
    """
    target = edited_body(control, rows, name)
    if len(control) != len(trial):
        return None
    changed = {4 * i for i, pair in enumerate(zip(control, trial)) if pair[0] != pair[1]}
    if not changed:
        return ()
    keep = []
    for row in rows:
        offset = int(row["offset"], 0)
        if offset not in changed:
            keep.append(row)
        elif has_length_edits([row]):
            return None
    if len(rows) - len(keep) != len(changed):
        return None
    if edited_body(trial, keep, name) != target:
        return None
    return tuple(sorted(changed))


def passes(allocation=False, assembler_extra=False):
    # Always replay the unchanged assembler and optimizer controls.
    if allocation and assembler_extra:
        raise ValueError("Choose one replay family")
    if allocation:
        return [""], ALLOCATION, []
    if assembler_extra:
        return ASSEMBLER_EXTRA, [], []
    return AS, OPT, GEN


def candidate_score(target, raw, rows):
    """Only equal-length outputs with fewer differing sites can reduce the ledger."""
    if len(raw) != len(target):
        return None
    sites = sum(a != b for a, b in zip(target, raw))
    return sites if sites < rows else None


def screen(base, job, allocation=False, assembler_extra=False, rank=False):
    assembler, optimizer, generator = passes(allocation, assembler_extra)
    name, command, rows = job
    if rank:
        assert has_length_edits(rows)
        assembler = list(dict.fromkeys([f for f in AS if "-r" not in f] + ASSEMBLER_EXTRA))
        optimizer = OPT + ALLOCATION
        generator = []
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
        target = edited_body(body(obj, name), rows, name)
        distance = edit_score(target) if has_length_edits(rows) else None

        def params(stage):
            return (folder / (stage + ".args")).read_text().splitlines()

        def saved(stage, arg):
            return folder / (stage + "-" + Path(arg).name)

        def assemble(binary, flags):
            run([base / "as1.orig", *asm[:-5], *flags.split(), binary,
                 "-o", obj, "-t", "symbols"], folder)

        candidates = {}

        def score(flag):
            raw = body(obj, name)
            if rank and flag:
                sites = candidate_score(target, raw, len(rows))
                if sites is not None:
                    # Several pass settings can generate the same instructions.
                    # Keep one reproducible driver command per distinct output.
                    option = ("-Wab," if flag in assembler else "-Wo,") + flag.replace(" ", ",")
                    key = tuple(raw)
                    if key not in candidates or len(option) < len(candidates[key][1]):
                        candidates[key] = sites, option
            if distance:
                return f"{distance(raw)}:{len(raw) - len(target):+d}"
            return sum(a != b for a, b in itertools.zip_longest(target, raw))

        asm = params("as1")
        assert asm[-4] == "-o" and asm[-2] == "-t" and Path(asm[-3]) == obj
        scores = {}
        for flag in assembler:
            shutil.copyfile(saved("as1", asm[-1]), folder / "symbols")
            assemble(saved("as1", asm[-5]), flag)
            if not flag:
                assert obj.read_bytes() == original, name
            scores[flag or "control"] = score(flag)
        if (folder / "uopt.args").exists():
            opt, gen = params("uopt"), params("ugen")
            assert opt[-3] == "-t" and gen[-6::2] == ["-o", "-t", "-temp"]
            assert opt[-4] == gen[-7] and gen[-5] == asm[-5]
            for flag in ["", *optimizer, *generator]:
                shutil.copyfile(saved("uopt", opt[-2]), folder / "symbols")
                run([base / "uopt.orig", *opt[:-5], *(flag.split() if flag in optimizer else []),
                     saved("uopt", opt[-5]), "opt", "-t", "symbols", "temp"], folder)
                run([base / "ugen.orig", *gen[:-7], *(flag.split() if flag in generator else []),
                     "opt", "-o", "binary", "-t", "symbols", "-temp", "scratch"], folder)
                assemble("binary", "")
                if not flag:
                    assert obj.read_bytes() == original, name
                else:
                    scores[flag] = score(flag)
        if rank:
            leads = []
            for expected, (sites, option) in candidates.items():
                run(["../ido/ido5.3_recomp/cc", *command[:-3], option, "-o", obj, command[-1]], GAME)
                assert tuple(body(obj, name)) == expected, (name, option)
                leads.append((sites, option, distance(expected)))
            return name, len(rows), len(scores) - 1, scores["control"], sorted(leads)
        return name, scores


def function_objects(plan):
    """Read explicit function bindings from the expanded padder recipes."""
    bindings = {}
    for line in plan.splitlines():
        if "--function-object" not in line:
            continue
        args = shlex.split(line)
        for i, arg in enumerate(args):
            if arg == "--function-object":
                if i + 1 == len(args):
                    raise ValueError("Missing function object")
                value = args[i + 1]
            elif arg.startswith("--function-object="):
                value = arg.split("=", 1)[1]
            else:
                continue
            name, _, obj = value.partition("=")
            if not name or not obj or bindings.setdefault(name, obj) != obj:
                raise ValueError(f"Invalid or conflicting function object: {value}")
    return bindings


def select_command(name, candidates, index, bindings):
    if name not in bindings:
        return candidates[index].copy()
    # A matching control alone cannot identify the selected profile. Two
    # profiles can emit identical control words but differ on a source edit.
    matches = [args for args in candidates if args[-2] == bindings[name]]
    if len(matches) != 1:
        raise ValueError(f"Expected one compiler command for {name}: {bindings[name]}")
    return matches[0].copy()


def jobs(selected, all_fixed=False, length_edits=False):
    profiles = {}
    with (ROOT / "DOCS/WORKING_NOTES/5364-compiler-profile-screen-20270101.csv").open() as stream:
        for row in csv.DictReader(stream):
            if row["profile"] == "control":
                profiles[row["function"]] = row["source"], int(row["compile_index"])
    for file in ("5418-large-ido-profiles-20270101.csv", "5420-length-edit-profiles-20270101.csv"):
        with (ROOT / "DOCS/WORKING_NOTES" / file).open() as stream:
            for row in csv.DictReader(stream):
                profiles[row["function"]] = row["source"], int(row["compile_index"])
    profiles["func_150AE790"] = "src/game_DBA60.c", 1
    profiles["func_150E1D14"] = "src/game/generated_10EF60.c", 1
    profiles["func_15169070"] = "src/game_1944C0.c", 1
    profiles["func_1500E5C0"] = "src/game_3BA70.c", 0
    profiles["func_1505DADC"] = "src/game_83300.c", 0
    profiles["func_150C5568"] = "src/game/generated_F2820.c", 1
    profiles["func_15114A1C"] = "src/game/generated_13D350.c", 1
    profiles["func_15102D90"] = "src/game/generated_12FDD0.c", 1
    profiles["func_1507AA48"] = "src/game_A28B0.c", 1
    groups = {}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        for row in csv.DictReader(stream):
            groups.setdefault(row["function"], []).append(row)
    if selected:
        groups = {name: groups[name] for name in selected}
    else:
        groups = {name: rows for name, rows in groups.items()
                  if has_length_edits(rows) == length_edits
                  and (length_edits or all_fixed or len(rows) <= 12)}
    if not groups:
        return
    targets = set()
    for rows in groups.values():
        unit = rows[0]["filename"]
        folder = "game/" if unit == "entrypoint" or unit.startswith("generated_") else ""
        if unit.startswith("gu"):
            folder = "libultra/gu/"
        if unit == "initialize":
            folder = "libultra/os/"
        if unit in ("n_csplayer", "init_15550"):
            folder = "libultra/audio/"
        if unit == "xlitob":
            folder = "libultra/libc/"
        targets.add(f"build/src/{folder}{unit}.c.o")
    plan = subprocess.check_output(["make", "-Bn", *sorted(targets)], cwd=GAME, text=True)
    plan = plan.replace("\\\n", " ")
    bindings = function_objects(plan)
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
        command = select_command(name, commands[source], index, bindings)
        command[-1] = source
        yield name, command, groups[name]


def write_ranking(writer, results, groups):
    # Use the README's definition so dropping check-only rows earns no savings.
    modifies = runpy.run_path(str(ROOT / "scripts/verify-guard-counts.py"))["modifies"]
    writer.writerow(["function", "rows", "modifying", "trials", "control",
                     "sites", "modifying_saved", "driver_option", "distance", "distance_saved"])
    entries = []
    for name, count, trials, control, leads in results:
        assert count == len(groups[name])
        baseline = sum(map(modifies, groups[name]))
        original = int(control.split(":")[0])
        for sites, option, edits in leads or [(None, "", None)]:
            saved = None if sites is None else baseline - sites
            gain = None if edits is None else original - edits
            entries.append((name, count, baseline, trials, control, sites, saved, option, edits, gain))
    # Prefer candidates that improve both the ledger and the instruction stream.
    def priority(row):
        name, _, _, _, _, _, saved, option, _, gain = row
        if saved is None:
            return (3, name)
        tier = 0 if saved > 0 and gain > 0 else 1 if saved > 0 else 2
        return (tier, -gain, -saved, name, option)

    entries.sort(key=priority)
    writer.writerows(entries)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("-j", type=int, default=5)
    family = parser.add_mutually_exclusive_group()
    family.add_argument("--assembler-extra", action="store_true",
                        help="only replay extra assembler optimization settings")
    family.add_argument("--allocation", action="store_true",
                        help="only replay extra optimizer and register allocation settings")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--length-edits", action="store_true",
                      help="screen groups with inserted or omitted words")
    mode.add_argument("--all-fixed", action="store_true",
                        help="include all fixed-size groups with qualified owner profiles")
    mode.add_argument("--rank-length-edits", action="store_true",
                      help="rank distinct equal-length reductions under native CPU assembler "
                           "and optimizer settings, verifying each via the IDO driver")
    mode.add_argument("--check-removals", nargs=3, type=Path,
                      metavar=("CONTROL", "TRIAL", "LEDGER"),
                      help="compare raw objects against the control ledger for named functions")
    args = parser.parse_args()
    if args.check_removals:
        if not args.functions or args.assembler_extra or args.allocation:
            parser.error("provide function names without compiler replay flags")
        control, trial, ledger = args.check_removals
        with ledger.open() as stream:
            rows = list(csv.DictReader(stream))
        writer = csv.writer(sys.stdout, lineterminator="\n")
        writer.writerow(["function", "guard_rows", "removable", "raw_byte_offsets"])
        incompatible = False
        for name in args.functions:
            group = [row for row in rows if row["function"] == name]
            if len({row["filename"] for row in group}) != 1:
                parser.error(f"{name} must have exactly one guarded owner")
            offsets = removable_offsets(body(control, name), body(trial, name), group, name)
            if offsets is None:
                writer.writerow([name, len(group), "incompatible", ""])
                incompatible = True
            else:
                writer.writerow([name, len(group), len(offsets),
                                 " ".join(f"0x{x:X}" for x in offsets)])
        sys.exit(int(incompatible))
    if args.rank_length_edits and (args.allocation or args.assembler_extra):
        parser.error("ranking already includes both extra pass families")
    if (args.all_fixed or args.length_edits) and args.functions:
        parser.error("choose a group mode or a list of functions")
    queue = list(jobs(args.functions, args.all_fixed, args.length_edits or args.rank_length_edits))
    if args.rank_length_edits and any(not has_length_edits(job[2]) for job in queue):
        parser.error("ranking requires functions with length edits")
    family_args = (args.allocation, args.assembler_extra)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        base = Path(tmp)
        setup(base)
        with concurrent.futures.ThreadPoolExecutor(args.j) as pool:
            results = list(pool.map(lambda job: screen(base, job, *family_args, rank=args.rank_length_edits), queue))
    assembler, optimizer, generator = passes(*family_args)
    fields = ["control", *assembler[1:], *optimizer, *generator]
    writer = csv.writer(sys.stdout, lineterminator="\n")
    if args.rank_length_edits:
        write_ranking(writer, results, {name: rows for name, _, rows in queue})
        sys.exit(0)
    writer.writerow(["function", *fields])
    for name, scores in results:
        writer.writerow([name, *(scores.get(field, "") for field in fields)])
