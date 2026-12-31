"""Verify the indexed resource loader, including its two-stage slot publication."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                               UC_MIPS_REG_A3, UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_V0, UC_MIPS_REG_S0, UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

NAME = "func_1503D774"
UNIT = "src/game/generated_6A3D0.c"
TARGET = "build/" + UNIT + ".o"
ENTRY, LOAD, TABLE = 0x1503D774, 0x1502B6BC, 0x800D1C90
STACK, WRAPPER, RESOURCE = 0x210000, 0x180000, 0x190000


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_write(ENTRY, code)
    # Stub: nop, sw zero,0(a0), jr ra, move v0,s0. Hook after the entry nop.
    cpu.mem_write(LOAD, struct.pack(">4I", 0, 0xAC800000, 0x03E00008, 0x02001025))
    base = TABLE & 0x1FFFFFFF
    calls, writes = [], []

    def loader(u, pc, size, ctx):
        sp = u.reg_read(UC_MIPS_REG_SP)
        args = [u.reg_read(reg) for reg in (UC_MIPS_REG_A0, UC_MIPS_REG_A1,
                                             UC_MIPS_REG_A2, UC_MIPS_REG_A3)]
        assert args == [sp + 44, 2, 0, 2]
        assert struct.unpack(">II", u.mem_read(sp + 16, 8)) == (17, index)
        assert pc == LOAD + 4
        calls.append(LOAD)

    def store(u, access, address, size, value, ctx):
        if base <= (address & 0x1FFFFFFF) < base + 187 * 4:
            assert size == 4 and address & 0x1FFFFFFF == slot
            writes.append(value)

    cpu.hook_add(UC_HOOK_CODE, loader, begin=LOAD + 4, end=LOAD + 4)
    cpu.hook_add(UC_HOOK_MEM_WRITE, store)
    for index, mode, context in product(range(187), range(4), (0, 0x76543210)):
        calls.clear()
        writes.clear()
        slot = base + 4 * index
        value = 0 if mode == 2 else RESOURCE
        cpu.mem_write(WRAPPER, struct.pack(">I", value))
        cpu.mem_write(slot, struct.pack(">I", RESOURCE if mode == 0 else 0))
        cpu.reg_write(UC_MIPS_REG_S0, 0 if mode == 1 else WRAPPER)
        cpu.reg_write(UC_MIPS_REG_SP, STACK)
        cpu.reg_write(UC_MIPS_REG_RA, ENTRY + 144)
        cpu.reg_write(UC_MIPS_REG_A0, index)
        cpu.reg_write(UC_MIPS_REG_A1, context)
        cpu.emu_start(ENTRY, ENTRY + 144, count=64)
        assert cpu.reg_read(UC_MIPS_REG_PC) == ENTRY + 144
        assert cpu.reg_read(UC_MIPS_REG_SP) == STACK
        assert cpu.reg_read(UC_MIPS_REG_V0) == (2 if mode == 1 else 0)
        assert calls == ([] if mode == 0 else [LOAD])
        assert writes == ([], [0], [WRAPPER, 0], [WRAPPER, RESOURCE])[mode]
        assert struct.unpack(">I", cpu.mem_read(slot, 4))[0] == (RESOURCE if mode in (0, 3) else 0)


HARNESS = r"""
struct124 *D_800D1C90[187];
static struct124 resource, *wrapper;
static int mode, indexValue, bad, calls;
void *func_1502B6BC(s32 *output, s32 control, s32 *extra, s32 type, ...) {
    __builtin_va_list args;
    __builtin_va_start(args, type);
    int kind = __builtin_va_arg(args, int);
    int identity = __builtin_va_arg(args, int);
    __builtin_va_end(args);
    bad |= control != 2 || extra != NULL || type != 2 || kind != 17 || identity != indexValue;
    calls++;
    *output = 0x55555555;
    return mode == 1 ? NULL : &wrapper;
}

static int run(void) {
    for (indexValue = 0; indexValue < 187; indexValue++)
    for (mode = 0; mode < 4; mode++)
    for (int context = 0; context < 2; context++) {
        calls = 0;
        wrapper = mode == 2 ? NULL : &resource;
        D_800D1C90[indexValue] = mode == 0 ? &resource : NULL;
        int result = func_1503D774(indexValue, context ? 0x76543210 : 0);
        if (result != (mode == 1 ? 2 : 0) || calls != (mode != 0) || bad) return 1;
        if (D_800D1C90[indexValue] != ((mode == 0 || mode == 3) ? &resource : NULL)) return 2;
    }
    return 0;
}
__attribute__((force_align_arg_pointer)) void _start(void) {
    int result = run();
    __asm__ volatile("int $0x80" : : "a"(1), "b"(result) : "memory");
}
"""


def verify(tmp):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = tmp / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    assert (raw, refs) == payload(GAME / TARGET, NAME)
    assert len(raw) == 144 and len(refs) == 3
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == ENTRY and symbols["D_800D1C90"] == TABLE
    pos = elf_slot_offset(elf, ENTRY, 144)
    code = struct.pack(">36I", *bound_blob(raw, refs, symbols))
    with (GAME / "conker.us.bin").open("rb") as image:
        image.seek(0x6AC24)
        assert code == elf[pos:pos+144] == image.read(144)
    guest(code)
    source = (GAME / UNIT).read_text()
    start = source.index("s32 " + NAME + "(s32 identity,")
    unit = tmp / "loader.c"
    unit.write_text(source[:source.index("typedef struct")] +
                    "\n".join(line for line in source.splitlines() if line.startswith(
                        ("extern struct124 *D_800D1C90", "extern void *func_1502B6BC"))) +
                    "\n" + source[start:source.index("\n}", start) + 2] + HARNESS)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "loader"
        subprocess.run(native_command(opt) + [unit, "-o", exe], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print("36 direct words, 1496 guest runs, 4488 native runs")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as path:
        verify(Path(path))
