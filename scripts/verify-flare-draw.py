"""Verify the flare sprite renderer against the installed build and US image."""
import csv
from unittest.mock import patch
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_list_draw_1517e4a8_oracle as guest
from tools.tests import game_list_draw_1517e4a8_native as native
from tools.tests import game_list_render_1517e28c_oracle as callers
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1AB530.c.o"
NAME = "func_1517E4A8"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert raw == fitted and len(raw) == 1444 and refs == bindings and len(refs) == 29
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert all(row["function"] != NAME for row in csv.DictReader(table))

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    def retail(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        offset = addr - 0x14FD2B50
        data = rom[offset:offset + size]
        assert elf[pos:pos + size] == data
        return list(struct.unpack(f">{size // 4}I", data))

    code = list(bound_blob(raw, refs, symbols))
    assert code == retail(guest.ENTRY, 1444)
    assert code[0] == 0x27BDFF48 and code[-1] == 0x27BD00B8
    assert code[302] == 0xAFA300B0 and code[338] == 0x8FA300B0
    retail(guest.INIT, 96)
    retail(guest.DRAW, 72)
    palette = elf_slot_offset(elf, guest.PALETTE, 16)
    assert elf[palette:palette+16] == guest.TABLE
    with patch.object(guest, "OUT", tmp):
        report = guest.run(code)
    assert report["complete_private_equal_cases"] == report["cases"] > 0
    caller = retail(callers.ENTRY, guest.ENTRY - callers.ENTRY)
    assert caller.count(0x0C000000 | ((guest.ENTRY >> 2) & 0x03FFFFFF)) == 1
    installed = list(bound_blob(*payload(GAME / OWNER, "func_1517E28C"), symbols))
    assert installed == caller
    parent = callers.run(installed, caller)
    assert hex(guest.ENTRY) in parent["helper_targets"]
    print("list caller", parent["cases"], flush=True)

    source = (GAME / "src/game/generated_1AB530.c").read_text()
    start = source.index("Gfx *" + NAME + "(Gfx *commands")
    body = source[start:source.index("\n}", start)+2]
    text, count = native.harness(body)
    # The historical fixture passed the display-list cursor as a 32-bit integer.
    # Use the installed pointer interface on the provider side only.
    start = text.index("s32 func_150950D4(s32 output,")
    end = text.index("return(s32)(p+1);}", start) + len("return(s32)(p+1);}")
    provider = text[start:end].replace("s32 func_150950D4(s32 output,", "Gfx *func_150950D4(Gfx *p,")
    provider = provider.replace("Gfx*p=(Gfx*)(u32)output;", "").replace("return(s32)(p+1);", "return p+1;")
    text = text[:start] + provider + text[end:]
    prototype = next(line for line in source.splitlines() if line.startswith("Gfx *func_150950D4("))
    historical = next(line for line in text.splitlines() if line.startswith("s32 func_150950D4("))
    text = text.replace(historical, prototype)
    assert text.count(body) == 1 and count == report["cases"]
    def execute(candidate, opt):
        path = tmp / "flare.c"
        path.write_text(text.replace(body, candidate))
        exe = path.with_suffix("")
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", path, "-o", exe],
                       cwd=ROOT, check=True)
        return subprocess.run([exe], timeout=30).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert execute(body, opt) == 0
    for old, new in [("distance < 200000", "distance < 200001"),
                     ("packet.alpha = brightness;", "packet.animationStep = brightness;"),
                     ("1760000 /", "1750000 /")]:
        assert body.count(old) == 1
        assert execute(body.replace(old, new), "-O2") in (11, 12)
    print("native cases per profile", count, "three controls rejected")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
