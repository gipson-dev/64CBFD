"""Check the vertex callback's raw schedule, fitted slot and alias behavior."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.game_frame_timing_oracle import TimingOracle, put, read
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1514143C
NAME = "func_1514143C"


def guest(raw, fitted):
    obj, external, redirected = 0x300000, 0x400000, 0x500000
    slot = obj + 0x154
    patterns = (0, 0x80000000, 0x3F800000, 0xBF800000, 0x7F800000, 0xFF800000,
                0x7FC01234, 1, 0x7F7FFFFF)
    seen = [set(), set()]
    count = 0
    for dest in (0, external, obj+0x30, obj+0x34, obj+0x38, obj+0x3C, slot, slot-4):
        for i in range(len(patterns)):
            mem = {}
            put(mem, slot, dest)
            if dest:
                for base in (dest, redirected):
                    for off in (0, 4, 8):
                        if base+off != slot:
                            put(mem, base+off, 0xAAAAAAAA)
                for j in range(3):
                    value = redirected if dest+4*j == slot else patterns[(i+j) % len(patterns)]
                    put(mem, obj+0x34+4*j, value)
            expected = mem.copy()
            accesses = [("R", slot, 4, dest)]
            if dest:
                for off in (0, 4, 8):
                    ptr = read(expected, slot)
                    value = read(expected, obj+0x34+off)
                    accesses.extend([("R", slot, 4, ptr), ("R", obj+0x34+off, 4, value),
                                     ("W", ptr+off, 4, value)])
                    put(expected, ptr+off, value)
            for phase in (0, 8):
                count += 1
                for index, words in enumerate((raw, fitted)):
                    m = TimingOracle(words, mem.copy(), phase=phase, entry=ENTRY, arguments=(obj,)).run()
                    order = accesses.copy()
                    if not index and dest:
                        order[1], order[2] = order[2], order[1]
                    assert m.events == order and m.memory == expected and not m.calls, (m.events, order)
                    assert all(m.r[j] == m.before[j] for j in (*range(16, 24), 28, 29, 30, 31))
                    seen[index].update(m.visits)
    assert all(len(s) == 15 for s in seen)
    print(count, "guest cases per image", flush=True)


def verify(tmp):
    obj = "build/src/game_16DC80.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "vertex.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 60 and not refs and not bindings
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    assert [int(row["offset"], 0) for row in guards] == [4, 8, 12, 16, 20]
    words = list(struct.unpack(">15I", code))
    for row in guards:
        i = int(row["offset"], 0) // 4
        assert not row["insert_after"] and row["omit"] == "false"
        assert words[i] == int(row["expected"], 0) != int(row["replacement"], 0)
        words[i] = int(row["replacement"], 0)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 60)
    assert struct.unpack_from(">I", rom, 0x22E82C)[0] == ENTRY
    assert struct.pack(">15I", *words) == fitted == elf[pos:pos+60] == rom[0x16E8EC:0x16E928]
    guest(struct.unpack(">15I", code), words)

    source = (GAME / cmd[-1]).read_text()
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start)+2]
    test = tmp / "vertex.c"
    test.write_text("""
#include <ultra64.h>
#include "structs.h"
_Static_assert(__builtin_offsetof(struct210, unk154) == 0x154, "destination");
_Static_assert(__builtin_offsetof(struct210, unk34) == 0x34, "source");
__attribute__((noinline,noclone))
""" + body + """
static int run(void) {
    struct210 object;
    vertex result;
    s32 i;
    for (i = -32768; i <= 32767; ++i) {
        object.unk34 = (f32)i;
        object.unk38 = (f32)(i + 1);
        object.unk3C = (f32)(-i);
        object.unk154 = NULL;
        func_1514143C(&object);
        object.unk154 = &result;
        func_1514143C(&object);
        if (result.x != i || result.y != i+1 || result.z != -i) return 1;
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("vertex" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "65536 null and non-null pairs passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
