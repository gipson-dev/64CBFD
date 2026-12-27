"""Verify the attached strip callback, its IDO argument home and the secondary walker."""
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

ENTRY, WALKER, UPDATE, STOP = 0x151ACB60, 0x151671E8, 0x151AE3A8, 0x151FFF00
NAME = "func_151ACB60"
OBJ = "build/src/game/generated_1D92F0.c.o"
STACK = 0x100000


def compiler(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OBJ}.compact " in line]
    raw = tmp / "raw.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 52 and refs == {28: [("R_MIPS_26", "func_151AE3A8")]}
    assert code[32:36] == bytes.fromhex("afa40018")
    assert payload(GAME / OBJ, NAME) == (code, refs)
    # Omitting the lifetime hint must lose only the original delay-slot store.
    source = (GAME / cmd[-1]).read_text()
    hint = "(void)(input ? 1 : 0);"
    assert source.count(hint) == 1
    control = tmp / "control.c"
    control.write_text(source.replace(hint, ""))
    subprocess.run([*cmd[:-2], raw, control], cwd=GAME, check=True)
    assert payload(raw, NAME) == (code[:32] + bytes(4) + code[36:], refs)


def guest(rom):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    for entry, size in [(ENTRY, 52), (WALKER, 296)]:
        off = elf_slot_offset(elf, entry, size)
        code = elf[off:off+size]
        pos = entry - 0x15000000 + 0x2D4B0
        assert code == rom[pos:pos+size]
        cpu.mem_write(entry, code)
    registry = rom[0x22FF68:0x22FF68 + 101*52]
    assert struct.unpack_from(">I", registry, 48*52+4)[0] == ENTRY
    cpu.mem_write(0x8B4A8, registry)
    cpu.mem_write(UPDATE, bytes.fromhex("03e00008 00000000"))
    visits, calls = [], []

    def record(machine, pc, size, data):
        node = machine.reg_read(reg.UC_MIPS_REG_A0)
        if pc == ENTRY:
            visits.append(node)
        else:
            sp = machine.reg_read(reg.UC_MIPS_REG_SP)
            assert sp == STACK - 64 - 24
            assert machine.mem_read(sp + 24, 4) == struct.pack(">I", node)
            calls.append(node)

    for pc in (ENTRY, UPDATE):
        cpu.hook_add(UC_HOOK_CODE, record, begin=pc, end=pc)

    def word(address, value):
        cpu.mem_write(address, struct.pack(">I", value))

    for rows in range(4):
        for attached in range(16):
            visits.clear()
            calls.clear()
            nodes, expected = [], []
            for i in range(4):
                node = 0x20000 + i*0x2000
                actor, state = node+256, node+0x800
                if not i % 2:
                    word(0xDCE50 + (i//2)*0x1A0 + 48*4, node if rows & (1 << (i//2)) else 0)
                word(node+8, 0 if i % 2 else node+0x2000)
                word(node+0x1C, actor)
                word(actor+0x31C, state)
                word(state+0x9C, node+0xC00 if attached & (1 << i) else 0)
                if rows & (1 << (i//2)):
                    nodes.append(node)
                    if attached & (1 << i):
                        expected.append(node)
            cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
            cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
            cpu.emu_start(WALKER, STOP, count=10000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
            assert cpu.mem_read(0xDD190, 1) == bytes(1)
            assert visits == nodes and calls == expected
    print("64 connected walker cases passed")


def native(tmp):
    source = (GAME / "src/game/generated_1D92F0.c").read_text()
    start = source.index("void func_151ACB60(u8 *input) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
#include <ultra64.h>
typedef struct { u8 data[88]; } StripRecord151ACBD4;
static StripRecord151ACBD4 strip;
static struct State { u8 pad[0x9C]; StripRecord151ACBD4 *strip; } states[4];
static struct Actor { u8 pad[0x31C]; u8 *state; } actors[4];
static struct Node { u8 pad[0x1C]; u8 *actor; } nodes[4];
static int calls;
static u8 *argument;
void func_151AE3A8(u8 *input) { calls++; argument = input; }
""" + body + """
static int run(void) {
    for (int mask = 0; mask < 16; mask++) {
        for (int i = 0; i < 4; i++) {
            nodes[i].actor = (u8 *)&actors[i];
            actors[i].state = (u8 *)&states[i];
            states[i].strip = mask & (1 << i) ? &strip : NULL;
            calls = 0;
            argument = NULL;
            func_151ACB60((u8 *)&nodes[i]);
            if (calls != !!(mask & (1 << i))) return 1;
            if (argument != (calls ? (u8 *)&nodes[i] : NULL)) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp / "dispatch.c", tmp / "dispatch"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("strip != NULL", "strip == NULL"), ("func_151AE3A8(input);", ""),
                     ("func_151AE3A8(input);", "func_151AE3A8(input+4);")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("64 native cases per profile and three negative controls")


if __name__ == "__main__":
    rom = (GAME / "conker.us.bin").read_bytes()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        compiler(Path(folder))
        guest(rom)
        native(Path(folder))
