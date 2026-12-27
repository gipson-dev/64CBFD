"""Verify actor record update from fresh IDO code, production and retail."""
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
    name = "func_150C7968"
    obj = "build/src/game/generated_F4D20.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "record.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 84 and len(refs) == 3
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x150C7968, 84)
    linked = struct.unpack_from(">21I", elf, pos)
    retail = struct.unpack_from(">21I", rom, 0xF4E18)
    assert words == linked == retail

    entry = symbols[name]
    assert entry == 0x150C7968
    assert struct.unpack_from(">I", rom, 0x22D8D0)[0] == entry
    actor, state, record = 0x300000, 0x400000, 0x500000
    helper, global_ptr = symbols["func_15116110"], symbols["D_800DBEF4"]

    class RecordOracle(TimingOracle):
        def record_call(self, target):
            assert target == helper and self.r[4] == actor
            self.events.append(("CALL", target))

        def hook(self, target):
            # Simulate the helper changing the flag and replacing the record.
            self.memory[actor+0x73] = flag
            put(self.memory, actor+0x7C, out)
            for reg in (1, 2, 3, *range(4, 16), 24, 25):
                self.r[reg] = 0xABC00000 + reg

    seen = set()
    for flag in range(256):
        for out in (0, record):
            for value in (0, 15, 16, 0x7FFF, 0x8000, 0xFEDC, 0xFFFF):
                mem = {actor+0x73: flag ^ 4, record+0x13: 0xAD}
                mem.update(dict.fromkeys(range(STACK-24, STACK+16), 0))
                put(mem, actor+0x7C, 0 if out else record)
                if not flag & 4:
                    put(mem, global_ptr, state)
                    mem[state+0x21C], mem[state+0x21D] = divmod(value, 256)
                expected = mem.copy()
                expected[actor+0x73] = flag
                put(expected, actor+0x7C, out)
                events = [("W", STACK-4, 4, 0xDEAD0000), ("W", STACK, 4, actor),
                          ("CALL", helper), ("R", STACK, 4, actor), ("R", actor+0x73, 1, flag)]
                if not flag & 4:
                    events.extend([("R", global_ptr, 4, state), ("R", actor+0x7C, 4, out),
                                   ("R", state+0x21C, 2, value)])
                    if out:
                        result = (value >> 4) & 255
                        expected[out+0x13] = result
                        events.append(("W", out+0x13, 1, result))
                events.append(("R", STACK-4, 4, 0xDEAD0000))
                m = RecordOracle(words, mem, entry=entry, arguments=(actor,)).run()
                assert m.events == events and public(m.memory) == public(expected), (m.events, events)
                assert all(m.r[i] == m.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
                seen.update(m.visits)
    assert len(seen) == 21
    print("3584 guest traces passed", flush=True)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void func_150C7968(")
    body = source[start:source.index("\n}", start)+2]
    test = tmp / "record.c"
    test.write_text("""
#include <ultra64.h>
typedef struct { u8 data[0x7C]; u8 *record; } Actor;
static u8 *D_800DBEF4, *next;
static int calls;
static void func_15116110(u8 *actor) {
    ++calls;
    actor[0x73] ^= 4;
    ((Actor *)actor)->record = next;
}
__attribute__((noinline,noclone))
""" + body + """
static int run(void) {
    Actor actor;
    s16 state[0x110];
    u8 record[20];
    s32 i, mode;
    for (i = -32768; i <= 32767; ++i) {
        state[0x10E] = i;
        for (mode = 0; mode < 4; ++mode) {
            D_800DBEF4 = (mode & 2) ? 0 : (u8 *)state;
            actor.data[0x73] = mode & 2 ? 0 : 4;
            next = mode & 1 ? record : 0;
            actor.record = next ? 0 : record;
            record[19] = 0xAD;
            calls = 0;
            func_150C7968((u8 *)&actor);
            if (calls != 1 || record[19] != (mode == 1 ? (u8)((u16)i >> 4) : 0xAD)) return 1;
        }
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("record" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "262144 flag, record and signed halfword cases passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as scratch:
        verify(Path(scratch))
