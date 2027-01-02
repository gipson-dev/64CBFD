"""Verify the floor callback filter and guard-free IDO output."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import (Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32,
                     UC_HOOK_CODE)
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
SOURCE = "src/game/generated_15F680.c"
OBJECT = "build/" + SOURCE + ".o"
ENTRY = 0x15133894
STEP = 0x151337C0
QUERY = 0x15046C80
CALLBACK = 0x15131000


def direct_code():
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.replace("\\\n", " ").splitlines()
             if line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory() as temp:
        obj = Path(temp) / "floor.o"
        subprocess.run(args[:-3] + ["-o", obj, SOURCE], cwd=GAME, check=True)
        code, functions, refs = parse_object(obj)
    fn = functions["func_15133894"]
    start = fn["value"]
    assert fn["size"] == 320
    relocs = {p-start: r for p, r in refs.items() if start <= p < start+320}
    assert len(relocs) == 4
    words = bound_blob(code[start:start+320], relocs, {
        "func_151337C0": STEP, "func_15046C80": QUERY, "D_80089934": 0x80089934
    })
    blob = struct.pack(">80I", *words)
    offset = ENTRY - 0x15000000 + 0x2D4B0
    for name in ("conker.us.bin", "build/conker.us.bin"):
        assert (GAME / name).read_bytes()[offset:offset+320] == blob
    assert ",func_15133894," not in (GAME / "retail_word_patches.us.csv").read_text()
    return blob


def guest(blob):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0x10000, 0x80000, 0x15130000, 0x15040000):
        cpu.mem_map(base, 0x10000)
    cpu.mem_write(ENTRY, blob)
    actor, surface, stack, stop = 0x11000, 0x12000, 0x1F000, 0x1513F000
    cpu.mem_write(0x89938, struct.pack(">I", CALLBACK))
    events = []

    def dispatch(uc, address, size, data):
        events.append(address)
        a0, a1, a2, a3 = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        if address == STEP:
            assert a0 == actor
            uc.mem_write(actor+0x38, struct.pack(">fff", 4, 5 if mode != 3 else 8, 6))
        elif address == QUERY:
            assert uc.mem_read(a0, 12) == struct.pack(">fff", 4, 10, 6)
            assert (a1, a2, a3) == (0, 0x40400000, actor+0x110)
            uc.mem_write(a3, struct.pack(">f", 7))
            uc.mem_write(actor+0x130, struct.pack(">I", surface if mode != 4 else 0))
            uc.reg_write(reg.UC_MIPS_REG_V0, hit & 0xFFFFFFFF)
        else:
            assert a0 == actor
            assert struct.pack(">III", a1, a2, a3) == struct.pack(">fff", 1, 8, 3)
            sp = uc.reg_read(reg.UC_MIPS_REG_SP)
            assert uc.mem_read(sp+16, 8) == struct.pack(">fI", 7, actor+0x114)
            uc.reg_write(reg.UC_MIPS_REG_V0, 0x180)

    for fn in (STEP, QUERY, CALLBACK):
        cpu.mem_write(fn, struct.pack(">II", 0x03E00008, 0))
        cpu.hook_add(UC_HOOK_CODE, dispatch, begin=fn, end=fn)
    for mode in range(6):
        for flags in range(256):
            events.clear()
            hit = (0, 1, -1)[flags % 3] if mode == 5 else 1
            cpu.mem_write(actor+0x10, struct.pack(">f", 2))
            cpu.mem_write(actor+0x38, struct.pack(">fff", 1, 8, 3))
            cpu.mem_write(actor+0x60, struct.pack(">I", int(mode != 1)))
            cpu.mem_write(actor+0x73, bytes([int(mode != 2)]))
            cpu.mem_write(surface+0x4F, bytes([flags]))
            cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
            cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
            cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
            cpu.emu_start(ENTRY, stop, count=100)
            expected = [STEP]
            if mode not in (1, 2, 3):
                expected.append(QUERY)
                if hit and (mode == 4 or flags & 0x60 != 0x40):
                    expected.append(CALLBACK)
            assert events == expected, (mode, flags, events)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (0xFFFFFF80 if CALLBACK in events else 1)


def native():
    source = (GAME / SOURCE).read_text()
    types = source[source.index("typedef struct {\n    s16 values[9];"):source.index("} Motion15F680;")+16]
    start = source.index("s32 func_15133894(")
    wrapper = source[start:source.index("\n}", start)+2]
    fixture = """
#include <ultra64.h>
""" + types + """
static Motion15F680 actor;
static u8 surface[80];
static s32 hit, calls, error, flags;
struct HeightResult71820;
s32 func_151337C0(Motion15F680 *a) {
    a->position[1] = 5;
    return 0;
}
s32 func_15046C80(f32 *q, u16 kind, f32 low, struct HeightResult71820 *out) {
    if (q[1] != 10 || low != 3 || kind || (void *)out != &actor.height) error = 1;
    *(u8 **)((u8 *)&actor + 0x130) = surface;
    return hit;
}
static s32 callback(Motion15F680 *a, f32 x, f32 y, f32 z, f32 h, ContactVertices *v) {
    if (a != &actor || y != 8 || v != &actor.vertices) error = 1;
    calls++;
    return 0x180;
}
static s32 (*D_80089934[])(Motion15F680 *, f32, f32, f32, f32, ContactVertices *)
    = {NULL, callback};
""" + wrapper + """
void _start(void) {
    actor.radius = 2;
    actor.floorCallback = actor.flags = 1;
    for (hit = -1; hit <= 1; hit++) {
        for (flags = 0; flags < 256; flags++) {
            int expected = hit && (flags & 0x60) != 0x40;
            actor.position[1] = 8;
            surface[79] = flags;
            calls = 0;
            if (func_15133894((u8 *)&actor) != (expected ? -128 : 1)) error = 1;
            if (calls != expected) error = 1;
        }
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(error) : "memory");
}
"""
    with tempfile.TemporaryDirectory() as temp:
        src = Path(temp) / "floor.c"
        exe = src.with_suffix(".out")
        src.write_text(fixture)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", src, "-o", exe],
                           cwd=ROOT, check=True)
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    guest(direct_code())
    native()
    print("80 direct words, 1536 MIPS cases and 768 native cases per optimization passed")
