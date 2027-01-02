"""Verify the actor point wrapper's direct IDO output and post-call link read."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import (Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32,
                     UC_HOOK_CODE, UC_HOOK_MEM_READ)
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
SOURCE = "src/game_161520.c"
OBJECT = "build/" + SOURCE + ".o"
ENTRY = 0x1513A594
CALLEE = 0x1513A5E0


def direct_code():
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.replace("\\\n", " ").splitlines()
             if line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory() as temp:
        obj = Path(temp) / "point.o"
        subprocess.run(args[:-3] + ["-o", obj, SOURCE], cwd=GAME, check=True)
        code, functions, refs = parse_object(obj)
    fn = functions["func_1513A594"]
    start = fn["value"]
    assert fn["size"] == 76
    relocs = {p-start: r for p, r in refs.items() if start <= p < start+76}
    assert len(relocs) == 1
    words = bound_blob(code[start:start+76], relocs, {"func_1513A5E0": CALLEE})
    blob = struct.pack(">19I", *words)
    offset = ENTRY - 0x15000000 + 0x2D4B0
    for name in ("conker.us.bin", "build/conker.us.bin"):
        assert (GAME / name).read_bytes()[offset:offset+76] == blob
    assert ",func_1513A594," not in (GAME / "retail_word_patches.us.csv").read_text()
    return blob


def guest(blob):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x15130000, 0x10000)
    cpu.mem_map(0x10000, 0x10000)
    cpu.mem_write(ENTRY, blob)
    cpu.mem_write(CALLEE, struct.pack(">II", 0x03E00008, 0))
    actor, point, stack, stop = 0x11000, 0x12000, 0x1F000, 0x1513F000
    link = actor + 0x1D4
    events = []

    def dispatch(uc, address, size, data):
        events.append(tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3)))
        uc.mem_write(link, struct.pack(">I", value))
        for i in range(2, 16):
            uc.reg_write(reg.UC_MIPS_REG_0+i, 0xDEADBEEF)

    def read(uc, access, address, size, result, data):
        events.append((address, size, int.from_bytes(uc.mem_read(address, size), "big")))

    cpu.hook_add(UC_HOOK_CODE, dispatch, begin=CALLEE, end=CALLEE)
    cpu.hook_add(UC_HOOK_MEM_READ, read, begin=actor, end=actor+0x1FF)
    for slot in range(256):
        for value in (0, 0x13000):
            events.clear()
            context = 0xABCDE000 + slot
            cpu.mem_write(link, struct.pack(">I", value ^ 0x13000))
            cpu.mem_write(stack+16, struct.pack(">I", context))
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            for i, arg in enumerate((actor, point, 0x14000, 0xFFFF0000 | slot)):
                cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
            cpu.emu_start(ENTRY, stop, count=32)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert events == [(point, slot, context), (link, 4, value)], events


def native():
    source = (GAME / SOURCE).read_text()
    start = source.index("void func_1513A594(")
    wrapper = source[start:source.index("\n}", start)+2]
    fixture = """
#include <ultra64.h>
#include "game/actor_parts.h"
static struct127 actor;
static Position161520 point;
static int calls, error, index;
void func_1513A5E0(Position161520 *p, u8 slot, s32 context) {
    calls++;
    if (p != &point || slot != index / 2 || context != -1-index) error = 1;
    actor.unk1D4 = index & 1 ? (struct255 *)&point : NULL;
}
""" + wrapper + """
void _start(void) {
    for (index = 0; index < 512; index++) {
        func_1513A594(&actor, (s32)&point, 73, index / 2, -1-index);
        if (calls != index+1 || !!actor.unk1D4 != (index & 1)) error = 1;
    }
    if (__builtin_offsetof(struct127, unk1D4) != 0x1D4) error = 1;
    __asm__ volatile("int $0x80" : : "a"(1), "b"(error) : "memory");
}
"""
    with tempfile.TemporaryDirectory() as temp:
        src = Path(temp) / "point.c"
        exe = src.with_suffix(".out")
        src.write_text(fixture)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + [src, "-o", exe], cwd=ROOT, check=True)
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    guest(direct_code())
    native()
    print("19 direct words, 512 MIPS cases and 512 native cases per optimization passed")
