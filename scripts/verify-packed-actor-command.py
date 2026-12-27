"""Validate the packed actor command and execute the linked actor update."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_actor_byte_command_1506160c_guest as guest
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game_981E0.c"
ENTRY = 0x150721A4


def connected():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    assert rom[0x22B07C:0x22B080] == struct.pack(">I", ENTRY)

    def words(address, count):
        size = count * 4
        off = elf_slot_offset(elf, address, size)
        pos = address - 0x15000000 + 0x2D4B0
        code = elf[off:off+size]
        assert code == rom[pos:pos+size]
        return list(struct.unpack(f">{count}I", code))

    caller = words(ENTRY, 17)
    helper = dict(zip(range(guest.ENTRY, guest.ENTRY+432, 4), words(guest.ENTRY, 108)))
    count = 0
    for command, priority, gate, phase in product(range(256), (0, 255), (0, 1), (0, 8)):
        first = (command*17 + 171) & 255
        second = (command*31 + 205) & 255
        packed = (phase << 28) | (command << 16) | (second << 8) | first
        case = guest.Case(command=command, first=first, second=second, priority=priority,
                          flags=(command*19) & 255, forced=command & 1,
                          gates=(gate, 0, 0, 0), phase=phase)
        mem = guest.fixture(case)
        guest.put(mem, 0x800D154C, guest.ACTOR)
        guest.put(mem, 0x800D1580, packed)
        m = guest.Oracle(caller, case, entry=ENTRY, connected=helper, memory=mem, args=()).run()
        assert m.calls == [(guest.ENTRY, (guest.ACTOR, command, first, second, 0))]
        assert guest.public(m.memory) == guest.public(guest.reference(m.initial, case))
        assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:] and m.f == m.before_f
        count += 1
    print(count, "linked actor-command cases")


def native():
    src = (GAME / OWNER).read_text()
    start = src.index("void func_150721A4(")
    body = src[start:src.index("\n}", start)+2]
    code = r"""
#include <ultra64.h>
typedef struct { s32 tag; } struct127;
static struct127 actor;
static struct127 *D_800D154C = &actor;
static s32 D_800D1580;
static int calls, expected, bad;

void func_1506160C(struct127 *p, u8 command, u8 first, u8 second, u8 slot) {
    calls++;
    bad = p != &actor || command != expected || first != (u8)(expected + 11) ||
          second != (u8)(expected * 7 + 61) || slot;
}
""" + body + r"""
static int run(void) {
    for (expected = 0; expected < 256; expected++) {
        for (u32 high = 0; high < 256; high++) {
            D_800D1580 = (high << 24) | (expected << 16) |
                ((u8)(expected * 7 + 61) << 8) | (u8)(expected + 11);
            calls = bad = 0;
            func_150721A4();
            if (calls != 1 || bad) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path, exe = Path(folder)/"test.c", Path(folder)/"test"

        def run(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(code, opt) == 0
        for old, new in [(">> 16", ">> 24"), ("first, second", "second, first"),
                         ("second, 0", "second, 1")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("65536 native cases per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_150721A4", 68, 5)]})
    connected()
    native()
