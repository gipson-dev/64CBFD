"""Compare unpadded IDO output and relocations with production slots."""
import csv
from pathlib import Path
import runpy
import shlex
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_paired_ground_constructor_match import payload


def compile_literal_slot(tmp, obj, unit, symbol, value, entry, size):
    """Replay one literal unit independently of other units in the same owner."""
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    output = f"{obj}.{unit}.compact"
    command, = [line for line in plan.splitlines() if f" -o {output} " in line]
    args = shlex.split(next(part for part in command.split(" && ") if f" -o {output} " in part))
    raw = tmp / Path(output).name
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    pools = runpy.run_path(str(Path(__file__).with_name("verify-game-math-pools.py")))
    pools["check_pool"](raw, value, entry, size)
    code, refs = payload(raw, f"func_{entry:08X}")
    return code, {i: [(kind, symbol if n == ".rodata" else n) for kind, n in row]
                  for i, row in refs.items()}


def bind_literal_base(refs, base):
    """Apply the production padder's .rodata binding without changing addends."""
    return {i: [(kind, base if symbol == ".rodata" else symbol) for kind, symbol in entries]
            for i, entries in refs.items()}


def check_compiler(targets, *, suffix=".compact", literal_bases=None):
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {r["function"] for r in csv.DictReader(stream)}
    plan = subprocess.check_output(["make", "-Bn", *targets], cwd=GAME, text=True).splitlines()
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        for obj, functions in targets.items():
            command = next(l for l in plan if "/cc -c " in l and f" -o {obj}{suffix} " in l)
            args = shlex.split(command)
            source = args[-1]
            if source.startswith("build/"):
                recipe = next(l for l in plan if l.endswith(" > " + source))
                source = Path(tmp) / "processed.c"
                with source.open("wb") as stream:
                    subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
            raw = Path(tmp) / "raw.o"
            subprocess.run([*args[:-2], raw, source], cwd=GAME, check=True)
            for name, size, count in functions:
                assert name not in guards
                code, refs = payload(raw, name)
                assert len(code) == size and len(refs) == count
                if literal_bases and obj in literal_bases:
                    refs = bind_literal_base(refs, literal_bases[obj])
                assert (code, refs) == payload(GAME / obj, name)
