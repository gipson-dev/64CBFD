#!/usr/bin/env python3
"""Check the unguarded actor-effect updater with the Note 2391 fixtures."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, check_compiler

ROOT = GAME.parent
OBJ = "build/src/game_1FFF60.c.o"
MODULE = "tools.tests.game_actor_linked_effect_151d2c40_"


def verify():
    check_compiler({OBJ: [("func_151D2C40", 364, 10)]})
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        consumer = Path(tmp) / "conker"
        out = consumer / "build/game-actor-linked-effect-151d2c40-durable"
        out.mkdir(parents=True)
        for path in ("conker.us.bin", "include", "build/conker.us.elf"):
            (consumer / path).symlink_to(GAME / path)
        (out / "formatted.c").symlink_to(GAME / "src/game_1FFF60.c")
        # The fixture expects separate pre- and post-guard objects. Their payload
        # and relocation list are now identical, as check_compiler verifies.
        for name in ("portable-03.o", "guarded.o"):
            (out / name).symlink_to(GAME / OBJ)
        env = dict(os.environ, CBFD_CONSUMER_ROOT=tmp,
                   PYTHONPATH=os.pathsep.join([str(ROOT), *sys.path]))
        for test in ("guest", "caller", "fault", "native"):
            module = MODULE + test
            args = ["-m", module]
            if test == "native":
                # Retarget the negative control to the new spelling in a private
                # copy. Keep the original stimulus, expected results and checks.
                harness = (ROOT / (module.replace(".", "/") + ".py")).read_text()
                old = "effect->actorId != actor->unique_id"
                assert harness.count(old) == 1
                private = out / "native.py"
                private.write_text(harness.replace(old, "actor->unique_id != effect->actorId"))
                args = [str(private)]
            subprocess.run([sys.executable, "-B", *args], cwd=ROOT, env=env, check=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    verify()
