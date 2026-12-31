"""Compare the spatial volume callback with US code and an independent distance model."""
import csv
import itertools
import math
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY, RETURN, SP = 0x1000C7E8, 0x10020000, 0x80080000
NAME = "func_1000C7E8"
SOURCE = GAME / "src/init_B1B0.c"
LEDGER = GAME / "retail_word_patches.us.csv"
TARGET = "build/src/init_B1B0.c.o"
LOOKUP, SETUP, VOLUME, TRANSITION = 0x1000B1B0, 0x1000E704, 0x1000E40C, 0x1000D96C


def images(raw, fitted, elf):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 332 and len(refs) == 11 and refs == bindings
    assert code[-8:] == output[-8:] == bytes.fromhex("03e0000800000000")
    with LEDGER.open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = [i for i in range(0, 332, 4) if code[i:i+4] != output[i:i+4]]
    assert len(rows) == 20 and changes == [int(r["offset"], 0) for r in rows]
    for i, row in zip(changes, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for field, buf in (("expected", code), ("replacement", output)):
            assert int(row[field], 0) == struct.unpack_from(">I", buf, i)[0]
            expected = ";".join(":".join(pair) for pair in refs.get(i, [])) or "-"
            assert row[field + "_relocations"] == expected
    symbols = {n: r for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME][1:3] == (ENTRY, 332)
    addresses = {n: r[1] for n, r in symbols.items()}
    at = elf_slot_offset(elf, ENTRY, 332)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert struct.unpack_from(">I", rom, 0x2B45C)[0] == ENTRY
    retail = rom[0xC7E8:0xC934]
    assert retail == elf[at:at+332] == struct.pack(">83I", *bound_blob(output, refs, addresses))
    return retail, struct.pack(">83I", *bound_blob(code, refs, addresses))


def single(value):
    return struct.unpack(">f", struct.pack(">f", value))[0]


def cases():
    points = [(-4000, 0), (-3997, 4), (-4000, 90), (-4000, 91),
              (-4000, -89.875), (-4001.25, 0.5), (0, 0), (-8000, 255)]
    for mode, state, active, found, ceiling, (z, x) in itertools.product(
            (0, 0x30, 0x31), (0, 1, 2, 7), (0, 1, 7), (0, 1), (100, 1000, 13312), points):
        args = mode, state, active, found, ceiling, z, x
        calls = []
        if mode == 0x31:
            result = 0 if state == 2 else 2
            if result:
                calls.append((LOOKUP, 9))
                if not found:
                    calls.extend([(SETUP, 62, 0, 65535), (VOLUME, 62, 32767), (TRANSITION, 61, 62, 4)])
        else:
            active = active or 1
            result = active
            distance = single(math.sqrt(single(single((z + 4000)**2) + single(x*x))))
            volume = single(ceiling - single(distance * 10))
            calls.append((VOLUME, 62, int(max(100, min(ceiling, volume)))))
        yield args, (result, active, calls)


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)

    def service(machine, pc, size, data):
        assert machine.reg_read(reg.UC_MIPS_REG_SP) == SP - 24
        n = {LOOKUP: 1, SETUP: 3, VOLUME: 2, TRANSITION: 3}[pc]
        calls.append((pc, *(machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(n))))
        machine.reg_write(reg.UC_MIPS_REG_V0, found if pc == LOOKUP else 0xDEAD)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for address in (LOOKUP, SETUP, VOLUME, TRANSITION):
        cpu.hook_add(UC_HOOK_CODE, service, begin=address, end=address)
    for count, (args, expected) in enumerate(cases(), 1):
        mode, state, active, found, ceiling, z, x = args
        calls = []
        cpu.mem_write(0xBE9F0, struct.pack(">I", mode))
        cpu.mem_write(0x2B070, struct.pack(">I", active))
        cpu.mem_write(0x2C238, struct.pack(">f", ceiling))
        cpu.mem_write(0x80010, struct.pack(">f", x))
        for i, value in enumerate((state, 255, struct.unpack(">I", struct.pack(">f", z))[0], 0x40000000)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.emu_start(ENTRY, RETURN, count=120)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == RETURN and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        actual = cpu.reg_read(reg.UC_MIPS_REG_V0), struct.unpack(">I", cpu.mem_read(0x2B070, 4))[0], calls
        assert actual == expected, (args, actual, expected)
    return count


def native(folder):
    source = SOURCE.read_text()
    start = source.index("s32 func_1000C7E8(s32 state")
    body = source[start:source.index("\n}", start)+2]
    rows = []
    for args, (result, active, calls) in cases():
        volume = next((call[2] for call in calls if call[0] == VOLUME), -1)
        rows.append("{" + ",".join(map(str, (*args, result, active, len(calls), volume))) + "}")
    harness = r"""
#include <ultra64.h>
static s32 D_800BE9F0, D_8002B070, found, count, volume, error;
static f32 D_8002C238;
static void *func_1000B1B0(int id) { count++; error |= id != 9; return found ? &found : NULL; }
static void func_1000E704(int a,int b,int c) { count++; error |= a!=62 || b || c!=65535; }
static void func_1000E40C(int a,int b) { count++; error |= a!=62; volume=b; }
static void func_1000D96C(int a,int b,int c) { count++; error |= a!=61 || b!=62 || c!=4; }
#define sqrtf(x) __builtin_sqrtf(x)
""" + body + """
static const struct { int mode,state,active,present; float ceiling,z,x; int result,next,calls,output; }
cases[] = {
""" + ",\n".join(rows) + """
};
void _start(void) {
    unsigned i;
    for (i=0; i<sizeof(cases)/sizeof(cases[0]); i++) {
        D_800BE9F0=cases[i].mode;
        D_8002B070=cases[i].active;
        D_8002C238=cases[i].ceiling;
        found=cases[i].present;
        count=0;
        volume=-1;
        int result=func_1000C7E8(cases[i].state,255,cases[i].z,2,cases[i].x);
        error |= result!=cases[i].result || D_8002B070!=cases[i].next ||
                 count!=cases[i].calls || volume!=cases[i].output;
    }
    __asm__ volatile("int $0x80" :: "a"(1), "b"(error));
}
"""
    path, exe = folder / "volume.c", folder / "volume"
    path.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), "-fno-math-errno", path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {TARGET}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        folder = Path(tmp)
        raw = folder / "volume.o"
        prep, = [line.split(" > ")[0] for line in plan.splitlines()
                 if line.endswith(" > " + cmd[-1])]
        processed = folder / "volume.c"
        processed.write_bytes(subprocess.check_output(shlex.split(prep), cwd=GAME))
        subprocess.run([*cmd[:-2], raw, processed], cwd=GAME, check=True)
        for image in images(raw, GAME / TARGET, (GAME / "build/conker.us.elf").read_bytes()):
            assert guest(image) == 1728
        native(folder)
        print("Spatial volume passed 1728 cases per guest image and native profile.")
