"""Exercise the actor effect dispatcher against the retail table and live reset routine."""

import re
import shlex
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME

from tools.tests import game_actor_effect_dispatch_151c9ba0_match_guest as g
from tools.tests import game_actor_effect_dispatch_151c9ba0_match_native as native


def main():
    obj = "build/src/game/generated_1F4650.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    args = shlex.split(next(l for l in plan.splitlines() if f" -o {obj}.compact " in l))
    rom = (GAME / "conker.us.bin").read_bytes()
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        d = Path(tmp)
        g.O = native.O = d
        native.R = GAME.parent
        (d / "inventory-v3").mkdir()

        def code(pc, size):
            off = pc - 0x15000000 + 0x2D4B0
            return rom[off : off + size]

        (d / "inventory-v3/func_151C9ED4.bin").write_bytes(code(g.RESET, 100))
        (d / "original-target.bin").write_bytes(code(g.ENTRY, 584))
        start = g.TABLE - 0x80082B20 + 0x2275E0
        (d / "original-dispatch-table-v3.bin").write_bytes(rom[start : start + 204])
        (d / "selected-v15-generated.o").write_bytes((GAME / obj).read_bytes())
        (d / "candidate-v13.c").write_bytes((GAME / args[-1]).read_bytes())
        subprocess.run(
            [*args[:-2], d / "candidate-v13-owner.o", args[-1]], cwd=GAME, check=True
        )
        g.main()
        source, reset, harness, count = native.prepare()
        # Regenerate service stubs from the current prototypes. The original
        # oracle predates the SDK byte parameters and typed owner pointers.
        for name, params in re.findall(r"^void (func_15\w+)\(([^)]*)\);", source, re.M):
            if name == "func_151C9ED4":
                continue
            types = params.split(", ")
            args = ", ".join(f"{t} a{i}" for i, t in enumerate(types))
            values = ", ".join(f"(u32)a{i}" for i in range(len(types)))
            stub = f"void {name}({args}){{u32 a[]={{ {values} }};record(0x{name[5:]}u,{len(types)},a);}}"
            harness, n = re.subn(
                r"^(void|s32) " + name + r"\([^;]*?\)\{u32 a\[\].*$",
                stub,
                harness,
                flags=re.M,
            )
            assert n == 1, name
        for i, pc in enumerate(g.CHILDREN):
            name = f"func_{pc:08X}"
            ty = "void *" if pc == 0x1515572C else "s32"
            reset = reset.replace(f"void {name}(s32,s32);", f"void {name}({ty},u8);")
            harness = harness.replace(
                f"void {name}(s32 p,s32 tag){{reset_child({i},p,tag);}}",
                f"void {name}({ty} p,u8 tag){{reset_child({i},(s32)p,tag);}}",
            )
        for opt in ("-O0", "-O2", "-O3"):
            result = native.run_native(source, reset, harness, "live" + opt, opt)
            assert result["exit_code"] == 0
            print(opt, count, "native cases")


if __name__ == "__main__":
    main()
