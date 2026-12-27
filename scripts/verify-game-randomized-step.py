"""Verify the randomized attachment step from fresh IDO code, production and retail."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START


def verify(tmp):
    name = "func_1518F7C4"
    obj = "build/src/game/generated_1BA1D0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        raw = Path(scratch) / "step.o"
        subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
    assert len(code) == 148 and len(refs) == 6
    assert (code, refs) == payload(GAME / obj, name)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != name for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    pos = elf_slot_offset(elf, 0x1518F7C4, 148)
    linked = struct.unpack_from(">37I", elf, pos)
    retail = struct.unpack_from(">37I", rom, 0x1BCC74)
    assert words == linked == retail

    entry = symbols[name]
    assert entry == 0x1518F7C4
    assert struct.unpack_from(">I", rom, 0x23470C)[0] == entry
    guest(entry, struct.pack(">37I", *words), symbols)
    source = (GAME / cmd[-1]).read_text()
    start = source.index("s32 " + name + "(")
    end = source.index("} RandomStep1BA1D0;") + len("} RandomStep1BA1D0;")
    types = source[source.rindex("typedef struct {", 0, end):end]
    native(tmp, types, source[start:source.index("\n}", start)+2])


def guest(entry, image, symbols):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000, 0x30000)
    cpu.mem_map(0x80000, 0x40000)
    cpu.mem_write(entry, image)
    sample = symbols["func_150ADA68"]
    emit = symbols["func_1518F8E0"]
    callback = symbols["func_151905BC"]
    table = symbols["D_8008D67C"] & 0x1FFFFFFF
    delta = symbols["D_800BE9A4"] & 0x1FFFFFFF
    owner = 0x10000
    calls, seen = [], set()

    def hook(cpu, pc, size, data):
        if entry <= pc < entry + len(image):
            seen.add(pc)
            return
        calls.append(pc)
        if pc == sample:
            cpu.reg_write(reg.UC_MIPS_REG_F0, struct.unpack(">I", struct.pack(">f", random))[0])
        else:
            assert cpu.reg_read(reg.UC_MIPS_REG_A0) == owner
            if pc == emit:
                assert cpu.mem_read(owner+0x30, 12) == struct.pack(">fff", expected, base, scale)
                cpu.mem_write(owner+0x88, bytes([selector & 255]))
            else:
                assert pc == callback
                cpu.reg_write(reg.UC_MIPS_REG_V0, 0xABCDEF01)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0xBAD0)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, hook)
    # Synthetic table entries exercise signed indexing beyond the actual slot zero.
    cases = itertools.product((-128, -2, -1, 0, 1, 127), (0, 8), (0., 0.25, 0.5, 0.875),
                              (-2., 0., 3.5), (-4., 0., 1.5), (0., 0.5, 1., 2.))
    for count, (selector, phase, random, base, scale, step) in enumerate(cases, 1):
        calls.clear()
        sp = 0x30000 + phase
        expected = 2.25 + (base + random * scale) * step
        cpu.mem_write(owner+0x30, struct.pack(">fff", 2.25, base, scale))
        cpu.mem_write(owner+0x88, bytes([0 if selector == -1 else 255]))
        cpu.mem_write(delta, struct.pack(">f", step))
        cpu.mem_write(table-512, bytes(1024))
        cpu.mem_write(table+selector*4, struct.pack(">I", callback))
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
        cpu.reg_write(reg.UC_MIPS_REG_A0, owner)
        cpu.emu_start(entry, 0x20000, count=80)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000 and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert calls == [sample, emit] + ([] if selector == -1 else [callback])
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (1 if selector == -1 else 0xABCDEF01)
    assert len(seen) == 37
    print(count, "guest cases passed", flush=True)


def native(tmp, types, body):
    test = tmp / "step.c"
    test.write_text("""
#include <ultra64.h>
""" + types + """
typedef struct { u8 prefix[0x30]; RandomStep1BA1D0 step; } Owner;
_Static_assert(__builtin_offsetof(Owner, step.callback) == 0x88, "callback offset");
static Owner obj;
static f32 D_800BE9A4, sample, expected;
static s32 stage, selector;
static f32 func_150ADA68(void) { stage = stage == 0 ? 1 : -1; return sample; }
static void func_1518F8E0(u8 *p) {
    stage = stage == 1 && p == (u8 *)&obj && obj.step.value == expected ? 2 : -1;
    obj.step.callback = selector;
}
static s32 dispatch(u8 *p) {
    stage = stage == 2 && p == (u8 *)&obj ? 3 : -1;
    return -42;
}
static s32 (*D_8008D67C[])(u8 *) = {dispatch};
__attribute__((noinline,noclone))
""" + body + """
static int run(void) {
    s32 i;
    for (i = -32768; i <= 32767; ++i) {
        selector = (i & 1) ? -1 : 0;
        obj.step.callback = ~selector;
        obj.step.value = (f32)i;
        obj.step.base = -1.5f;
        obj.step.scale = 2.0f;
        D_800BE9A4 = 0.5f;
        sample = (i & 255) / 256.0f;
        expected = i + sample - 0.75f;
        stage = 0;
        if (func_1518F7C4((u8 *)&obj) != (selector ? 1 : -42)) return 1;
        if (stage != (selector ? 2 : 3)) return 2;
    }
    return 0;
}
""" + START)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("step" + opt)
        subprocess.run(native_command(opt) + ["-mstackrealign", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "65536 native cases passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
