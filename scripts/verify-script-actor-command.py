"""Validate the script actor command and execute the linked actor update."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_actor_byte_command_1506160c_guest as guest
from tools.tests.game_actor_byte_command_1506160c_selector_caller import HELPERS, Oracle
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game_A28B0.c"
ENTRY = 0x150771F0


def connected():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    assert rom[0x22B378:0x22B37C] == struct.pack(">I", ENTRY)

    def words(address, count):
        size = count * 4
        off = elf_slot_offset(elf, address, size)
        pos = address - 0x15000000 + 0x2D4B0
        code = elf[off:off+size]
        assert code == rom[pos:pos+size]
        return list(struct.unpack(f">{count}I", code))

    caller = words(ENTRY, 41)
    helpers = {}
    for addr, size in [(guest.ENTRY, 108), (HELPERS[0], 7), (HELPERS[1], 7)]:
        helpers.update(zip(range(addr, addr+size*4, 4), words(addr, size)))
    count = 0
    for value, path, priority, phase in product(range(256), range(4), (0, 255), (0, 8)):
        mode = (value or 255) if path & 2 else 0
        selector = (255 - value or 255) if path & 1 else 0
        command = 1 if selector else 2
        first, second = value, value ^ 0xA5
        case = guest.Case(command=command, first=first, second=second, priority=priority,
                          gates=(phase, 0, 0, 0), phase=phase)
        mem = guest.fixture(case)
        guest.put(mem, 0x800D154C, guest.ACTOR)
        for i, byte in enumerate((first, second, selector, mode)):
            mem[0x800D1890+i] = byte
        m = Oracle(caller, case, entry=ENTRY, connected=helpers, memory=mem, args=()).run()
        if mode:
            expected = dict(m.initial)
            for i, byte in enumerate((3 if selector else 2, 255, first)):
                expected[guest.ACTOR+0xA4+i] = byte
            assert m.calls == [(HELPERS[int(bool(selector))], (guest.ACTOR, first))]
        else:
            expected = guest.reference(m.initial, case)
            assert m.calls == [(guest.ENTRY, (guest.ACTOR, command, first, second, 0))]
        assert guest.public(m.memory) == guest.public(expected)
        assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:] and m.f == m.before_f
        count += 1
    print(count, "linked actor-command cases")


def native():
    src = (GAME / OWNER).read_text()
    start = src.index("void func_150771F0(")
    body = src[start:src.index("\n}", start)+2]
    code = r"""
#include <ultra64.h>
typedef struct { s32 tag; } struct127;
static struct127 actor;
static struct127 *D_800D154C = &actor;
static u8 D_800D1890, D_800D1891, D_800D1892, D_800D1893;
static int calls, bad;
void func_1506160C(struct127 *p, u8 command, u8 first, u8 second, u8 slot) {
    calls++;
    bad = p != &actor || command != (D_800D1892 ? 1 : 2) || first != D_800D1890 ||
          second != D_800D1891 || slot || D_800D1893;
}
void func_1502EA60(u8 *p, s32 v) {
    calls++;
    bad = p != (u8 *)&actor || v != D_800D1890 || !D_800D1893 || D_800D1892;
}
void func_1502EA7C(u8 *p, s32 v) {
    calls++;
    bad = p != (u8 *)&actor || v != D_800D1890 || !D_800D1893 || !D_800D1892;
}
""" + body + r"""
static int run(void) {
    for (int mode = 0; mode < 256; mode++) {
        for (int selector = 0; selector < 256; selector++) {
            D_800D1890 = mode + selector;
            D_800D1891 = selector ^ 165;
            D_800D1892 = selector;
            D_800D1893 = mode;
            calls = bad = 0;
            func_150771F0();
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
        for old, new in [("1 : 2", "2 : 1"), ("first, second", "second, first"),
                         ("1502EA60", "1502EA7C")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("65536 native cases per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_150771F0", 164, 23)]})
    connected()
    native()
