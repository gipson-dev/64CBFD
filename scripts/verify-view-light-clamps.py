"""Check the signed view-light clamps before and after branch scheduling."""
import csv
import io
from contextlib import redirect_stdout
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_view_light_script_150ecc70_guest as guest
from tools.tests import game_view_light_script_150ecc70_native as native
from tools.tests import game_view_light_script_150ecc70_callers as callers
from tools.tests import game_view_light_script_150ecc70_connected as connected
from tools.tests import game_view_light_script_150ecc70_faults as faults

NAME = "func_150ECC70"
ENTRY = 0x150ECC70
SOURCE = "src/game/generated_1199D0.c"
OBJ = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and OBJ + ".compact " in line]
    raw = tmp / "raw.o"
    subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == 339 * 4 and len(fitted) == 341 * 4
    assert len(refs) == 76 and {i + (8 if i >= 596 else 0): r for i, r in refs.items()} == sites
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) // 4 for r in rows] == [9, 102, 104, 147, 148]
    assert [bool(r["insert_after"]) for r in rows] == [False] * 3 + [True] * 2
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY
    offset = elf_slot_offset(elf, ENTRY, 1376)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(ENTRY - 0x14FD2B50)
        retail = rom.read(1376)
    assert struct.pack(">341I", *bound_blob(fitted, sites, symbols)) + bytes(12) == retail
    assert retail == elf[offset:offset+1376]
    direct = list(bound_blob(code, refs, symbols))
    original = list(struct.unpack_from(">341I", retail))
    for i in (9, 102, 104):
        assert direct[i] + 2 == original[i]
    assert all(direct[i] == original[i] for i in range(147) if i not in (9, 102, 104))
    assert direct[147:149] == [0x1000001B, 0xE6100190]
    assert original[147:151] == [0, 0xE6100190, 0x1000001C, 0x3C0140C0]
    assert direct[149:] == original[151:]
    (tmp / "baseline").symlink_to(GAME.parent, target_is_directory=True)
    return direct, original


def native_checks(tmp):
    source = (GAME / SOURCE).read_text()
    start = source.index("s32 func_1509BE40(s32, ...);")
    body = source[start:source.index("\n}", start)+2]
    native.out = tmp
    count = native.vectors()
    # Use the current game's count-only fixed argument and s32 result.
    start = native.HARNESS.index("void func_1509BFB0(")
    end = native.HARNESS.index("void func_150495B0(", start)
    harness = native.HARNESS[:start] + """
s32 func_1509BFB0(s32 count, ...) {
    __builtin_va_list va;
    u32 a[5], i;
    check(count >= 0 && count <= 2);
    if (bad) return 0;
    a[0] = count;
    __builtin_va_start(va, count);
    for (i = 1; i < 3 + (u32)count; i++) a[i] = __builtin_va_arg(va, s32);
    __builtin_va_end(va);
    call(0x1509BFB0, a, 3 + (u32)count);
    ++submitIndex;
    if (rows[rowIndex].mode & 4) {
        view.unk84 ^= (s32)0x55AA00FFu;
        for (i=0; i<3; ++i) *pointer(i) = 17.25f + 31.f*(f32)submitIndex + (f32)i;
    }
    return 0;
}
""" + native.HARNESS[end:]
    for before, after in [("", ""), ("range = 900;", "range = 901;"),
                          ("radius = 180;", "radius = 181;"),
                          ("radius = range >> 1;", "radius = 900 >> 1;"),
                          ("range = 1190;", "range = 1191;"),
                          ("radius = 231;", "radius = 232;")]:
        assert before in body
        initial = guest.fixture(guest.Case())
        init = "view.unk134=(s32)0x%Xu;view.unk190=number(0x%Xu);" % (
            guest.read(initial, guest.VIEW+0x134), guest.read(initial, guest.VIEW+0x190))
        path = tmp / "light.c"
        exe = tmp / "light"
        path.write_text(native.PRE + "\n" + body.replace(before, after) +
                        '\n#include "native-vectors.h"\n' +
                        harness.replace("/*INITIAL_FIELDS*/", init) +
                        native.START.replace("void _start(void)",
                            "__attribute__((force_align_arg_pointer)) void _start(void)"))
        for opt in (["-O2"] if before else ["-O0", "-O2", "-O3"]):
            subprocess.run(native.native_command(opt) + ["-fstrict-aliasing",
                           "-fsanitize=float-cast-overflow", path, "-o", exe], check=True)
            assert (subprocess.run([exe], timeout=10).returncode == 0) == (not before)
    print("Native cases per profile", count)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        with patch.object(guest, "streams", return_value=verify(tmp)):
            cases = list(guest.cases())
            for case in cases:
                raw, original = [guest.check(words, case) for words in guest.streams()]
                assert guest.observable(raw) == guest.observable(original)
            print("Guest cases", len(cases))
            native_checks(tmp)
            callers.out = connected.out = faults.out = tmp
            # The legacy reports also print installation status for their old source.
            with redirect_stdout(io.StringIO()):
                assert callers.main()["cases_per_stream"] == 80
                assert connected.main()["target_cases_per_stream"] == 960
                assert faults.main()["access_fault_pairs"] == 158
            print("80 dispatcher cases, 960 provider cases and 158 access fault pairs passed")
