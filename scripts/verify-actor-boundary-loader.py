"""Verify the unguarded actor boundary loader against the US image."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_resource_table_loader_150163d0_oracle as guest
from tools.tests import game_resource_table_loader_150163d0_callers as callers
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_150163D0"
SOURCE = GAME / "src/game/generated_43880.c"


def verify(tmp):
    target = "build/src/game/generated_43880.c.o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and " -o " + target + ".compact " in line]
    obj = tmp / "independent-selected.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE.relative_to(GAME)], cwd=GAME, check=True)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        assert not any(r["function"] == NAME for r in csv.DictReader(f))
    raw, refs = payload(obj, NAME)
    assert (raw, refs) == payload(GAME / target, NAME)
    assert len(raw) == 300 and len(refs) == 3
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    at = elf_slot_offset(elf, guest.ENTRY, 304)
    symbols = {"D_800D18B0": guest.GLOBAL, "func_1502B7F0": guest.HELPER}

    def bind():
        return struct.pack(">75I", *bound_blob(raw, refs, symbols))

    assert elf[at:at+304] == bind() + bytes(4) == rom[0x43880:0x439B0]
    script = tmp / "test.ld"
    script.write_text("SECTIONS { .text 0x150163D0 : SUBALIGN(4) { *(.text) } }")
    for low in (0, 0x7ffc, 0x8000, 0xfffc):
        symbols.update(D_800D18B0=0x800D0000 | low, func_1502B7F0=0x15020000 | low)
        definitions = [f"--defsym={k}={v:#x}" for k, v in symbols.items()]
        subprocess.run(["mips-linux-gnu-ld", "-T", script, "-e", NAME, *definitions,
                        "-o", "linked", obj], cwd=tmp, check=True)
        subprocess.run(["mips-linux-gnu-objcopy", "-j", ".text", "-O", "binary",
                        "linked", "text.bin"], cwd=tmp, check=True)
        assert (tmp / "text.bin").read_bytes()[:300] == bind()
    with patch.object(guest, "out", tmp):
        report = guest.main()
        assert report["cases"] == 195 and report["retail_words_visited"] == 74
        assert callers.main()["cases"] == 195


DRIVER = r"""
#include <stdarg.h>
_Static_assert(sizeof(ActorBoundaryGroup) == 8, "group stride");
ActorBoundaryGroup *D_800D18B0;
static ActorBoundaryGroup table[14];
static u32 result, resource, calls;

u32 func_1502B7F0(void **out, u32 depth, ...) {
    va_list args;
    va_start(args, depth);
    if (out == (void **)&D_800D18B0 && depth == 3 && va_arg(args, int) == 12 &&
        va_arg(args, u32) == resource && va_arg(args, int) == 9) calls++;
    va_end(args);
    D_800D18B0 = table;
    return result;
}

static int run(void) {
    u32 results[] = {0, 1, 0x7fffffff, 0x80000000, 0xffffffff};
    for (u32 n = 0; n <= 12; n++) {
        for (u32 j = 0; j < 5; j++) {
            result = results[j];
            int success = j == 1 || j == 2;
            for (u32 i = 0; i < 14; i++) {
                table[i] = (ActorBoundaryGroup){
                    (ActorBoundary *)(i == n ? 0 : 128 + 12*i), 12+i, 98-i};
            }
            calls = 0;
            resource = n + 19;
            D_800D18B0 = NULL;
            func_150163D0(resource);
            if (calls != 1 || D_800D18B0 != (success ? table : NULL)) return 1;
            for (u32 i = 0; i < 14; i++) {
                u32 expected = i == n ? 0 : 128 + 12*i;
                if (success && i < n) expected += (u32)table;
                if ((u32)table[i].entries != expected || table[i].count != 12+i ||
                    table[i].id != 98-i) return 2;
            }
        }
    }
    return 0;
}
"""


def native(tmp):
    code = SOURCE.read_text()
    path = tmp / "test.c"
    exe = tmp / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new, status in [("", "", 0), ("count - 1", "count", 2),
                                 (" > 0)", " >= 0)", 1), ("resource, 9", "resource, 8", 1)]:
            assert not old or code.count(old) == 1
            path.write_text(code.replace(old, new) + DRIVER + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing",
                           path, "-o", exe], cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == status, (opt, old)
    print("75 unguarded words, four rebases, 65 cases and three controls per native profile passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
        native(Path(directory))
