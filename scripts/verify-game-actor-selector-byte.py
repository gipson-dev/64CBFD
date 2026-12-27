"""Verify actor selector lookup from fresh IDO code, production and retail."""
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
    name = "func_150849CC"
    obj = "build/src/game/generated_AEB40.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "selector.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 76 and not refs
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x150849CC, 76)
    linked = struct.unpack_from(">19I", elf, pos)
    retail = struct.unpack_from(">19I", rom, 0xB1E7C)
    assert words == linked == retail

    entry = symbols[name]
    assert entry == 0x150849CC
    for site in (0x1502CAC0, 0x1502CD88, 0x15186AB0, 0x15189644):
        offset = site - 0x14FD2B50
        at = elf_slot_offset(elf, site, 8)
        assert elf[at:at+8] == rom[offset:offset+8]
        assert struct.unpack_from(">I", elf, at)[0] == 0x0C000000 | ((entry >> 2) & 0x3FFFFFF)

    actor, table = 0x300000, 0x400000
    seen = set()
    for case in range(512):
        first, fallback = (case, 255-case) if case < 256 else (0, case - 256)
        index = max(first or fallback, 1) - 1
        for out in (0, 0x500000, table):
            mem = {actor+0x1C9: first, table+index: (index+133) & 255}
            put(mem, actor+0x2C4, table)
            events = [("R", actor+0x1C9, 1, first)]
            if not first:
                mem[actor+0x2C8] = fallback
                events.append(("R", actor+0x2C8, 1, fallback))
            if out:
                put(mem, out, 0xDEADBEEF)
            expected = mem.copy()
            if out:
                put(expected, out, index)
                events.append(("W", out, 4, index))
            value = expected[table+index]
            events.extend([("R", actor+0x2C4, 4, table), ("R", table+index, 1, value)])
            m = TimingOracle(words, mem, entry=entry, arguments=(actor, out)).run()
            assert m.events == events and public(m.memory) == expected and m.r[2] == value
            seen.update(m.visits)
    print("1536 guest traces passed,", len(seen), "words reached", flush=True)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("s32 func_150849CC(")
    body = source[start:source.index("\n}", start)+2]
    test = tmp / "selector.c"
    test.write_text("""
#include <ultra64.h>
typedef struct { u8 prefix[0x2C4]; u8 *table; u8 fallback; } Actor;
_Static_assert(__builtin_offsetof(Actor, fallback) == 0x2C8, "layout");
__attribute__((noinline,noclone))
""" + body + """
static int run(void) {
    Actor actor;
    u8 table[255];
    s32 x, y, index, want, before, after;
    actor.table = table;
    for (x = 0; x < 255; ++x) table[x] = (u8)(x + 133);
    for (x = 0; x < 256; ++x) {
        actor.prefix[0x1C9] = x;
        for (y = 0; y < 256; ++y) {
            actor.fallback = y;
            want = x ? x-1 : y ? y-1 : 0;
            index = -1;
            before = func_150849CC((u8 *)&actor, &index);
            after = func_150849CC((u8 *)&actor, 0);
            if (index != want || before != table[want] || after != before) return 1;
        }
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("selector" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "65536 pairs passed with and without index output")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
