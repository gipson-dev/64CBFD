"""Compare unpadded IDO output and relocations with production slots."""
import csv
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.experiments.game_paired_ground_constructor_match import payload


def check_compiler(targets, *, suffix=".compact"):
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
                assert (code, refs) == payload(GAME / obj, name)
