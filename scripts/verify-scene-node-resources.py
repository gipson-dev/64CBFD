"""Exercise the scene resource initializer and slot 22 opacity callback."""
import itertools
from pathlib import Path
import struct
import tempfile

import unicorn as uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import test_game_node_resource_initializer_match as resource

OWNER = "src/game/generated_5D2C0.c"
RESOURCE = 0x1502FFD8
OPACITY = 0x150333A8


def opacity_cases():
    # Explicit expected alpha values include equality, the sentinel and unordered inputs.
    heights = [(-10000., -9900., 255), (-9999., -9900., 0), (0., 299., 0),
               (0., 300., 255), (0., 301., 255), (-350., -51., 0),
               (float("nan"), 0., 255), (0., float("nan"), 255)]
    for mode, flag, linked, values in itertools.product((0, 1, 2), (0, 1, 255), (0, 1), heights):
        reference, y, alpha = values
        remove = mode != 1 and flag != 0
        yield (mode, flag, linked, reference, y, int(remove),
               73 if mode == 1 or flag else alpha, 0 if remove and linked else 19)


def guest_opacity(code):
    cpu = uc.Uc(uc.UC_ARCH_MIPS, uc.UC_MODE_MIPS32 | uc.UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15033000, 0x1000)
    cpu.mem_write(OPACITY, code)
    cpu.mem_write(0x97B68, struct.pack(">f", -10000.))
    stop = 0x15033FF0
    for mode, flag, linked, ref, y, result, alpha, child in opacity_cases():
        cpu.mem_write(0xC35EA, bytes([mode]))
        cpu.mem_write(0x100003, bytes([73]))
        cpu.mem_write(0x1100AD, bytes([flag]))
        cpu.mem_write(0x110118, struct.pack(">f", ref))
        cpu.mem_write(0x110018, struct.pack(">f", y))
        cpu.mem_write(0x11031C, struct.pack(">I", 0x80120000 if linked else 0))
        cpu.mem_write(0x12011A, bytes([19]))
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80100000)
        cpu.reg_write(reg.UC_MIPS_REG_A1, 0x80110000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(OPACITY, stop, count=50)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result
        assert cpu.mem_read(0x100003, 1)[0] == alpha and cpu.mem_read(0x12011A, 1)[0] == child


def native(test, source):
    def body(address):
        start = source.index(f"s32 func_{address:08X}(")
        return source[start:source.index("\n}", start) + 2]

    loader = resource.NATIVE_PREFIX + body(RESOURCE) + resource.NATIVE_RUNNER
    rows = []
    for mode, flag, linked, ref, y, result, alpha, child in opacity_cases():
        words = struct.unpack(">II", struct.pack(">ff", ref, y))
        rows.append("{" + ",".join(map(str, (mode, flag, linked, *words, result, alpha, child))) + "}")
    opacity = """
#include <stddef.h>
typedef unsigned char u8;
typedef float f32;
typedef int s32;
static u8 D_800C35EA;
static f32 D_80097B68 = -10000.0f;
static unsigned cases[][8] = {
""" + ",\n".join(rows) + "\n};\n" + body(OPACITY) + """
static unsigned node[32], actor[208], attached[80];
void _start(void) {
    u8 *n = (u8 *)node, *a = (u8 *)actor, *p = (u8 *)attached;
    int failed = 0;
    for (unsigned i = 0; i < sizeof(cases)/sizeof(*cases); ++i) {
        unsigned *c = cases[i];
        D_800C35EA = c[0]; a[0xAD] = c[1];
        *(u8 **)(a + 0x31C) = c[2] ? p : 0;
        actor[0x118/4] = c[3]; actor[0x18/4] = c[4];
        n[3] = 73; p[0x11A] = 19;
        if ((unsigned)func_150333A8(n, a) != c[5] || n[3] != c[6] || p[0x11A] != c[7]) failed = 1;
    }
    __asm__ volatile("int $0x80"::"a"(1),"b"(failed):"memory");
    __builtin_unreachable();
}
"""
    for opt in ("-O0", "-O2", "-O3"):
        for name, code in (("resource", loader), ("opacity", opacity)):
            assert test.run_native(name + opt, code, opt) == (0, "")
    for name, code, old, new in [
        ("mask", loader, "actor[0x66] & 0xC", "actor[0x66] & 8"),
        ("rollback", loader, "                *(u8 **)(node + 0x28) = 0;", ""),
        ("threshold", opacity, "< *(f32 *)", "<= *(f32 *)"),
        ("sentinel", opacity, "!= D_80097B68", "== D_80097B68"),
    ]:
        assert old in code
        assert test.run_native(name, code.replace(old, new))[0] != 0


def verify(tmp, elf, source):
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, size):
        start = elf_slot_offset(elf, addr, size)
        offset = addr - 0x15000000 + 0x2D4B0 if addr < 0x80000000 else addr - 0x80000000 + 0x1A4AC0
        code = elf[start:start + size]
        assert code == rom[offset:offset + size]
        return code

    assert linked(0x15030D08, 4) == struct.pack(">I", 0x0C000000 | ((RESOURCE >> 2) & 0x3FFFFFF))
    assert linked(0x800841C0 + 22 * 4, 4) == struct.pack(">I", OPACITY)
    assert linked(0x80097B68, 4) == struct.pack(">f", -10000.)
    guest_opacity(linked(OPACITY, 152))
    test = resource.GameNodeResourceInitializerMatchTests()
    test.out = tmp
    test.original = list(struct.unpack_from(">96I", rom, 0x5D488))
    test.fitted = list(struct.unpack(">96I", linked(RESOURCE, 384)))
    # check_compiler compares the object text and relocations with a fresh IDO build.
    obj = GAME / f"build/{OWNER}.o"
    test.raw = list(bound_blob(*payload(obj, "func_1502FFD8"), resource.screen.recovery.SYMBOLS))
    assert test.raw == test.original
    test.test_02_all_selector_kind_flag_bytes_outputs_and_failures()
    native(test, source)
    print("10112 resource and 144 opacity guest cases, three native profiles and four controls passed")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_1502FFD8", 384, 7), ("func_150333A8", 152, 4)]})
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder), (GAME / "build/conker.us.elf").read_bytes(), (GAME / OWNER).read_text())
