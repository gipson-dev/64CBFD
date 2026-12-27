"""Verify actor high-half update from fresh IDO code, production and retail."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_frame_timing_oracle import STACK, TimingOracle, put, public
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def verify(tmp):
    name = "func_150C78E0"
    obj = "build/src/game/generated_F4D20.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "high.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 80 and len(refs) == 3
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x150C78E0, 80)
    linked = struct.unpack_from(">20I", elf, pos)
    retail = struct.unpack_from(">20I", rom, 0xF4D90)
    assert words == linked == retail

    entry = symbols[name]
    assert entry == 0x150C78E0
    assert struct.unpack_from(">I", rom, 0x22D8B8)[0] == entry
    actor, state = 0x300000, 0x400000
    helper, global_ptr = symbols["func_151150BC"], symbols["D_800DBEF4"]

    class HighHalfOracle(TimingOracle):
        def record_call(self, target):
            assert target == helper and self.r[4] == actor
            self.events.append(("CALL", target))

        def hook(self, target):
            for reg in (1, 2, 3, *range(4, 16), 24, 25):
                self.r[reg] = 0xABC00000 + reg

    seen = set()
    values = (0, 0xFFFF, 0x10000, 0x7FFFFFFF, 0x80000000, 0x80001234, 0xFFFF0000, 0xFFFFFFFF)
    for flag in range(256):
        for value in values:
            mem = dict.fromkeys(range(STACK-24, STACK+16), 0)
            mem[actor+0x73] = flag
            put(mem, actor+0x3C, 0x55AA55AA)
            if not flag & 4:
                put(mem, global_ptr, state)
                put(mem, state+0x21C, value)
            expected = mem.copy()
            events = [("W", STACK-4, 4, 0xDEAD0000), ("R", actor+0x73, 1, flag)]
            if not flag & 4:
                result = (-(value >> 16) & 0xFFFF) << 16
                put(expected, actor+0x3C, result)
                events.extend([("R", global_ptr, 4, state), ("R", state+0x21C, 4, value),
                               ("W", actor+0x3C, 4, result), ("CALL", helper)])
            events.append(("R", STACK-4, 4, 0xDEAD0000))
            m = HighHalfOracle(words, mem, entry=entry, arguments=(actor,)).run()
            assert m.events == events and public(m.memory) == public(expected), (m.events, events)
            assert all(m.r[i] == m.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
            seen.update(m.visits)
    assert len(seen) == 20
    print("2048 guest traces passed", flush=True)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void func_150C78E0(")
    body = source[start:source.index("\n}", start)+2]
    test = tmp / "high.c"
    test.write_text("""
#include <ultra64.h>
static u8 *D_800DBEF4, *seen;
static u32 observed, calls;
static void func_151150BC(u8 *actor) {
    ++calls;
    seen = actor;
    observed = *(u32 *)(actor + 0x3C);
}
__attribute__((noinline,noclone))
""" + body + """
static int run(void) {
    u32 actor[32], state[0x88];
    u32 hi, mode, want;
    for (hi = 0; hi < 65536; ++hi) {
        for (mode = 0; mode < 4; ++mode) {
            state[0x87] = (hi << 16) | (mode & 1 ? 0xFFFFU : 0U);
            D_800DBEF4 = (mode & 2) ? 0 : (u8 *)state;
            ((u8 *)actor)[0x73] = mode & 2 ? 4 : 0;
            actor[15] = 0x55AA55AA;
            calls = 0;
            func_150C78E0((u8 *)actor);
            if (mode & 2) {
                if (calls || actor[15] != 0x55AA55AA) return 1;
            } else {
                want = ((65536U - hi) & 65535U) << 16;
                if (calls != 1 || seen != (u8 *)actor || observed != want || actor[15] != want) return 2;
            }
        }
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("high" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "262144 flag and high-half cases passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
