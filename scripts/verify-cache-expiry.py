"""Verify the cache sweep against the US image and the frame caller."""
import ast
from pathlib import Path
import runpy
import shlex
import shutil
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments import game_cache_expiry_1517abb0_match as screen
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_1A8060.c.o"
TEST = "tools.tests.game_cache_expiry_1517abb0_"


def native(tmp, source):
    # Reuse the original independent reference model without its old source mutations.
    fixture = GAME.parent / "tools/tests/game_cache_expiry_1517abb0_native.py"
    parts = {n.targets[0].id: ast.literal_eval(n.value)
             for n in ast.parse(fixture.read_text()).body if isinstance(n, ast.Assign)
             and isinstance(n.targets[0], ast.Name) and n.targets[0].id in ("header", "tail")}
    body = source[source.index("#define CACHE_SLOT_1517"):source.index("#undef CACHE_SLOT_1517")]
    program = parts["header"] + body + parts["tail"] + START.replace(
        "void _start(void)", "__attribute__((force_align_arg_pointer)) void _start(void)")

    def run(opt, code):
        exe = tmp / "native"
        subprocess.run([*native_command(opt, True), "-fno-builtin", "-x", "c", "-", "-o", exe],
                       input=code.encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, program) == 0
    for old, new in [("group < 2", "group < 1"), ("entry->age--", "entry->age = 0"),
                     ("(col) * sizeof(CacheEntry1517)", "(col) * 0"),
                     ("CACHE_SLOT_1517(group, row, col)->allocation", "entry->allocation"),
                     ("row < count", "row + 1 < count"), ("(s32)col < slots", "(s32)col + 1 < slots")]:
        assert body.count(old) == 1
        assert run("-O2", program.replace(body, body.replace(old, new))) > 0
    print("2880 native cases per optimization and six negative controls")


def verify(tmp):
    check_compiler({OBJ: [(screen.NAME, 336, 7)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "variant-split.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    screen.link_owner(GAME.parent, tmp, raw, screen.OWNER)
    native(tmp, (GAME / args[-1]).read_text())
    addresses = {r[1]: r[2][1] for r in screen.symbol_rows((GAME / "build/conker.us.elf").read_bytes())}
    retail = struct.unpack_from(">84I", (GAME / "conker.us.bin").read_bytes(), 0x1A8060)
    # The fault fixture expects its retail-equivalent input under retail.o.
    for obj, name in [(raw, "retail.o"), (GAME / OBJ, "padded.o")]:
        data, refs = screen.payload(obj, screen.NAME)
        assert tuple(screen.bound_blob(data, refs, {s: addresses[s] for v in refs.values()
                                                    for _, s in v})) == retail
        shutil.copyfile(obj, tmp / name)
    with patch.object(screen, "OUT", tmp), patch.object(screen, "ROOT", GAME.parent):
        from tools.tests import game_cache_expiry_1517abb0_guest as guest
        result = guest.run()
        print(result)
        assert result["aliases"] == 6 and not result["missing"]
        for name in ("caller", "faults"):
            runpy.run_module(TEST + name, run_name="__main__")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
