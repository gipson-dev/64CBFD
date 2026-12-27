"""Verify packed actor field writes from fresh IDO code, production and retail."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path


from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_frame_timing_oracle import TimingOracle, put, public
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def verify(tmp):
    name = "func_15079F6C"
    obj = "build/src/game_A28B0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "packed.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 80 and len(refs) == 10
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x15079F6C, 80)
    linked = struct.unpack_from(">20I", elf, pos)
    retail = struct.unpack_from(">20I", rom, 0xA741C)
    assert words == linked == retail

    assert struct.unpack_from(">I", rom, 0x22B4FC)[0] == symbols[name] == 0x15079F6C
    ptr, src = 0x800D154C, 0x800D1890
    for i in range(256):
        actor = 0x80300000 + (i % 4) * 0x1000
        hi, lo, third, last = i, i ^ 0xFF, (i + 13) & 255, i ^ 0x55
        initial = {actor + j: 0xA5 for j in range(0x220, 0x230)}
        put(initial, ptr, actor)
        put(initial, src, hi << 24 | lo << 16 | third << 8 | last)
        expected = dict(initial)
        put(expected, actor + 0x224, hi << 8 | lo, 2)
        expected[actor + 0x22B] = third
        expected[actor + 0x226] = last
        machine = TimingOracle(words, initial, entry=symbols[name]).run()
        assert public(machine.memory) == expected and len(machine.visits) == 20
        assert machine.events == [
            ("R", src, 1, hi), ("R", src+1, 1, lo), ("R", ptr, 4, actor),
            ("W", actor+0x224, 2, hi << 8 | lo), ("R", src+2, 1, third),
            ("R", ptr, 4, actor), ("W", actor+0x22B, 1, third),
            ("R", ptr, 4, actor), ("R", src+3, 1, last), ("W", actor+0x226, 1, last)]
    print("256 guest traces passed", flush=True)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void func_15079F6C(")
    body = source[start:source.index("\n}", start)+2]
    test = tmp / "packed.c"
    test.write_text("""
#include <ultra64.h>
#include "variables.h"
struct127 *D_800D154C;
u8 D_800D1890, D_800D1891, D_800D1892, D_800D1893;
_Static_assert(__builtin_offsetof(struct127, unk224) == 0x224, "packed");
_Static_assert(__builtin_offsetof(struct127, unk226) == 0x226, "last");
_Static_assert(__builtin_offsetof(struct127, unk22B) == 0x22B, "third");
__attribute__((noinline,noclone))
""" + body + """
static struct127 actor;
static int run(void) {
    u32 i, j;
    u8 *bytes = (u8 *)&actor;
    D_800D154C = &actor;
    for (i = 0; i < 65536; ++i) {
        for (j = 0x220; j < 0x230; ++j) bytes[j] = 0xA5;
        D_800D1890 = i >> 8;
        D_800D1891 = i;
        D_800D1892 = i ^ 0xAB;
        D_800D1893 = (i >> 8) ^ 0xCD;
        func_15079F6C();
        if (actor.unk224 != i || actor.unk22B != (u8)(i ^ 0xAB) ||
            actor.unk226 != ((i >> 8) ^ 0xCD)) return 1;
        for (j = 0x220; j < 0x230; ++j)
            if ((j < 0x224 || j > 0x226) && j != 0x22B && bytes[j] != 0xA5) return 2;
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("packed" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "65536 native combinations passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
