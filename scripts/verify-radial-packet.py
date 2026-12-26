"""Check the direct radial callback, its O32 angle reload and native dispatcher type."""
from pathlib import Path
import re
import runpy
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments import game_radial_packet_151470fc_match as match
from tools.tests import game_radial_packet_151470fc_caller as caller
from tools.tests import game_radial_packet_151470fc_native as native
from tools.tests import game_radial_packet_151470fc_oracle as oracle

OBJ = "build/src/game/generated_173D40.c.o"


def verify(tmp):
    check_compiler({OBJ: [(match.NAME, 540, 16)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    rom = (GAME / "conker.us.bin").read_bytes()
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    assert sections[".game"][1] == rom[0x2D4B0:0x2275E0]
    assert sections[".game_data"][1] == rom[0x2275E0:0x255880]
    assert struct.unpack_from(">I", sections[".game_data"][1], 0x8AA00 + 22*4 - 0x82B20)[0] == oracle.ENTRY
    retail = struct.unpack_from(">135I", rom, 0x1745AC)
    assert oracle.words(raw) == retail == oracle.words(GAME / OBJ)

    # Supply the current unguarded build to both historical padder paths.
    match.OUT = tmp
    state = dict(rom=rom, after=raw, retail=GAME / OBJ, raw_words=oracle.words(raw),
                 retail_words=retail, guards=GAME / "retail_word_patches.us.csv")
    stats = oracle.run(state)
    assert stats["retail_words_visited"] == 135
    print(stats, flush=True)
    assert oracle.home_alias(state) == [0xFFFF8001] * 3
    print(caller.run(state), flush=True)
    print(caller.factory(state), flush=True)

    # Use the installed definitions in place of the guarded proposal in the fixture.
    unit = (GAME / "src/game/generated_173D40.c").read_text()
    dispatch = (GAME / "src/game/generated_176A00.c").read_text()
    signature = re.search(r"^typedef s32 \(\*RadialCallback176A00\).*?;", dispatch, re.M)[0]
    native.p = tmp
    native.fn = re.search(r"^s32 func_151470FC\(.*?^}", unit, re.M | re.S)[0]
    native.typ = unit[unit.index("typedef struct RadialPacket173D40"):unit.index("extern f32 D_800A5730")]
    native.typ += unit[unit.index("/* The O32 callback"):unit.index(match.COMMENT)]
    native.typ += '\n#include "cbfd_function_names.h"\n' + signature + "\n"
    native.typ += native.fn.split("{", 1)[0] + ";\n"
    native.typ += ('_Static_assert(__builtin_types_compatible_p(__typeof__(&submitRadialEffectPacket), '
                   'RadialCallback176A00), "radial dispatcher ABI");\n')
    print(native.run(state))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
