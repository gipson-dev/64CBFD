"""Check the direct list relocation loop with the existing loader and caller models."""

import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from verify_ido_slots import GAME, check_compiler, payload

from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_record_relocation_1509cf28_oracle as oracle

SRC = "src/game/generated_C9EC0.c"
OBJ = "build/" + SRC + ".o"
NAME = "func_1509CF28"


def main():
    check_compiler({OBJ: [(NAME, 300, 3)]})
    text = (GAME / SRC).read_text()
    body = re.search(r"^s32 func_1509CF28\([^;]*?\) \{.*?^}", text, re.M | re.S)[0]
    core = SimpleNamespace(ROOT=GAME.parent, SELECTED=body, bound_blob=bound_blob)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        out = Path(folder)
        plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
        cmd = shlex.split(
            next(
                l
                for l in plan.splitlines()
                if "/cc -c " in l and " -o " + OBJ + ".compact " in l
            )
        )
        obj = out / "raw.o"
        subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
        normal, normal_refs = payload(GAME / OBJ, NAME)
        words = struct.unpack_from(
            ">75I", (GAME / "conker.us.bin").read_bytes(), 0xCA3D8
        )
        q = dict(
            retail_words=words,
            raw=raw,
            refs=refs,
            normal=normal,
            normal_refs=normal_refs,
        )
        print(oracle.guest(core, q), flush=True)
        print(oracle.connected(core, q), flush=True)
        print(oracle.native(core, out), flush=True)


if __name__ == "__main__":
    main()
