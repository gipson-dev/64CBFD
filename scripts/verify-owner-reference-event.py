"""Verify the class 40 owner event handler through its retail callback dispatch."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, CALLER, RELEASE = 0x151347CC, 0x15169160, 0x1516972C
NAME = "func_151347CC"
OBJ = "build/src/game_161520.c.o"
STACK, RECORD, EVENT = 0x100000, 0x50000, 0x60000


def compiler(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OBJ}.compact " in line]
    raw = tmp / "raw.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 292
    assert refs == {i: [("R_MIPS_26", "func_1516972C")] for i in (0x48, 0x94, 0xBC)}
    assert payload(GAME / OBJ, NAME) == (code, refs)


def guest(rom):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    for entry, size in [(ENTRY, 292), (CALLER, 20)]:
        off = elf_slot_offset(elf, entry, size)
        code = elf[off:off+size]
        pos = entry - 0x15000000 + 0x2D4B0
        assert code == rom[pos:pos+size]
        cpu.mem_write(entry, code)
    descriptor = 0x8008B4A8 + 40*52
    raw = rom[0x2307A4:0x2307A8]
    assert raw == struct.pack(">I", ENTRY)
    cpu.mem_write((descriptor & 0x1FFFFFFF)+28, raw)
    cpu.mem_write(RELEASE, bytes.fromhex("03e00008 00000000"))
    calls = []

    def release(machine, pc, size, data):
        calls.append(machine.reg_read(reg.UC_MIPS_REG_A0))

    cpu.hook_add(UC_HOOK_CODE, release, begin=RELEASE, end=RELEASE)
    for mode in range(32):
        first = 0x80000001
        second = first if mode & 16 else 0xFEDCBA98
        current = [first, second, EVENT, 0][mode & 3]
        request = struct.pack(">IIBB", first, second, 11, 99)
        for command in range(256):
            actor = bytearray([0xA5]*128)
            actor[24] = request[4] if mode & 4 else 17
            actor[28:32] = struct.pack(">I", current)
            actor[61] = 5 if mode & 8 else 4
            cpu.mem_write(RECORD, bytes(actor))
            cpu.mem_write(EVENT, request)
            calls.clear()
            for r, value in [(0, RECORD), (2, EVENT), (3, 0xABCD0000 | command), (6, descriptor)]:
                cpu.reg_write(reg.UC_MIPS_REG_S0+r, value)
            cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
            cpu.emu_start(CALLER, CALLER+20, count=120)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALLER+20
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
            matches = current == first or actor[24] == request[4]
            cleanup = (command in (0, 3) or command == 17 and actor[61] == 5) and matches
            if command == 22:
                cleanup = current == EVENT
            if command == 45 and current in (first, second):
                index = int(current == first)
                actor[28:32] = request[4*index:4*index+4]
                actor[24] = request[8+index]
            assert calls == ([RECORD] if cleanup else [])
            assert cpu.mem_read(RECORD, 128) == actor and cpu.mem_read(EVENT, 10) == request
    print("8192 connected callback cases passed")


def native(tmp):
    source = (GAME / "src/game_161520.c").read_text()
    start = source.index("void func_151347CC(struct102 *record, s32 *request, u8 command) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
#include <ultra64.h>
/* This descriptor uses a whole owner word at +0x1C. */
typedef struct { s32 words[32]; } struct102;
static struct102 actor;
static int calls;
static void func_1516972C(struct102 *p) { calls += p == &actor ? 1 : 2; }
""" + body + """
static int run(void) {
    for (int mode = 0; mode < 32; mode++) {
        s32 event[] = {-123456, mode & 16 ? -123456 : -987654, 0};
        s32 refs[] = {event[0], event[1], (s32)event, 0};
        u8 *bytes = (u8 *)event;
        bytes[8] = 11;
        bytes[9] = 99;
        for (int i = 0; i < 256; i++) {
            s32 owner = refs[mode & 3];
            u8 tag = mode & 4 ? bytes[4] : 17;
            int match = owner == event[0] || tag == bytes[4];
            int cleanup = (i == 0 || i == 3 || (i == 17 && (mode & 8))) && match;
            if (i == 22) cleanup = owner == (s32)event;
            actor.words[7] = owner;
            ((u8 *)&actor)[24] = tag;
            ((u8 *)&actor)[61] = mode & 8 ? 5 : 4;
            calls = 0;
            func_151347CC(&actor, event, i);
            if (i == 45 && (owner == event[0] || owner == event[1])) {
                int index = owner == event[0];
                owner = event[index];
                tag = bytes[8+index];
            }
            if (calls != cleanup || actor.words[7] != owner || ((u8 *)&actor)[24] != tag) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp / "reference.c", tmp / "dispatch"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("request + 9", "request + 8"), ("pair[1] ==", "pair[1] !="),
                     ("0x3D) == 5", "0x3D) == 4")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("8192 native cases per profile and three negative controls")


if __name__ == "__main__":
    rom = (GAME / "conker.us.bin").read_bytes()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        compiler(Path(folder))
        guest(rom)
        native(Path(folder))
