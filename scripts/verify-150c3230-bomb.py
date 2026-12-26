#!/usr/bin/env python3
"""Exercise the bomb callback through the actor interaction dispatch block."""
import argparse
import csv
import itertools
import subprocess
import sys
import tempfile
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
sys.path.insert(0, str(GAME.parent))
from tools.pad_generated_object import parse_object
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START as NATIVE_START

ENTRY, SIZE = 0x150C3230, 836
START, END = 0x1504AB00, 0x1504AB38
ACTOR, SP = 0x80130000, 0x801F0000
PLAYERS = 0x800CC2D0
OWNER, HOLDER = PLAYERS + 812, PLAYERS + 2 * 812
UPDATES = (0x15059C84, 0x1505A770, 0x15058898, 0x1505B5F8)
ANIMATE, FOLLOW, PULSE, EVENT, REMOVE = 0x1505E650, 0x1507C324, 0x1508B20C, 0x1506AC8C, 0x15060F28


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def execute(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    offset = START - 0x15000000 + 0x2D4B0
    cpu.mem_write(START, image[offset:offset+END-START])
    cpu.mem_write(ENTRY, code)
    read_reg = cpu.reg_read

    def read(addr, length):
        return bytes(cpu.mem_read(addr & 0x1FFFFFFF, length))

    def write(addr, data):
        cpu.mem_write(addr & 0x1FFFFFFF, data)

    def hook(uc, pc, size, user):
        calls.append(pc)
        sp = read_reg(reg.UC_MIPS_REG_SP)
        assert sp == SP - 96
        a0, a1, a2, a3 = (read_reg(reg.UC_MIPS_REG_A0+i) for i in range(4))
        if pc != PULSE:
            assert a0 == ACTOR
        if pc == UPDATES[0]:
            assert read(ACTOR+0xF8, 4) == pack("I", 0x4000001)
            assert read(ACTOR+0x2C, 12) == (velocity if restore and not held else bytes(12))
        elif pc == UPDATES[2]:
            assert a1 == (0x40000000 if restore and not held else 0)
        elif pc == UPDATES[3]:
            assert a1 == 0x40800000
        elif pc == ANIMATE:
            assert (a1, a2, a3) == (animation, 0, 0)
            assert read(sp+16, 12) == bytes(12)
        elif pc == FOLLOW:
            assert a1 == HOLDER
        elif pc == PULSE:
            assert (a2, a3) == (0x40400000, 0x44610000)
        elif pc == EVENT:
            assert a1 == (11 if mode else 14)
            assert read(a2, 20) == pack("I3fI", OWNER, 1., 2., 3., final_holder)
        elif pc == REMOVE:
            assert a1 == 1
        uc.reg_write(reg.UC_MIPS_REG_PC, read_reg(reg.UC_MIPS_REG_RA))

    for service in (*UPDATES, ANIMATE, FOLLOW, PULSE, EVENT, REMOVE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=service, end=service)
    cpu.hook_add(UC_HOOK_CODE, lambda uc, pc, size, user: uc.emu_stop(), begin=END, end=END)
    velocity = pack("3f", -1., 2., -3.)
    results = []
    for mode, override, fuse, kind, restore, moving in itertools.product(
            (0, 1), (0, 1), (0, 1, 2, 3, 600), (None, 0, 0x1F9, 0x1FB, 5), (0, 1), (0, 1)):
        held = kind is not None
        animation = {None: 0, 0x1F9: 2, 0x1FB: 3}.get(kind, 1)
        released = kind == 5 and fuse != 0
        final_holder = 3 if held and not released else 0
        cancelled = released or (not mode and not override and not held)
        explode = fuse != 0 and (cancelled or fuse <= 2)
        expected = [*UPDATES, ANIMATE]
        if held:
            expected.append(FOLLOW)
        if explode:
            expected.extend([EVENT, REMOVE])
        elif fuse and mode:
            expected.append(PULSE)
        calls = []
        write(ACTOR, bytes(812))
        write(ACTOR, pack("I", 38))
        write(ACTOR+0x14, pack("3f", 1., 2., 3.))
        write(ACTOR+0x28, pack("f", moving))
        write(ACTOR+0x3C, pack("f", 8.))
        write(ACTOR+0x65, bytes([3 if held else 0]))
        write(ACTOR+0xF8, pack("I", 1))
        write(ACTOR+0x124, bytes([2]))
        write(ACTOR+0x180, pack("f", 4.))
        write(ACTOR+0x222, bytes([restore]))
        write(ACTOR+0x2E4, pack("I", fuse))
        write(OWNER+0x14, velocity)
        write(HOLDER, pack("I", 5 if kind == 5 else 1))
        write(HOLDER+0x84, pack("H", kind or 0))
        for off in (0x104, 0x125, 0x1CA):
            write(HOLDER+off, bytes([7]))
        write(0x800BE616, bytes([mode]))
        write(0x800C35EA, bytes([override]))
        write(0x800BE9E4, pack("I", 2))
        write(SP-96, b"\xaa"*96)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0)
        cpu.emu_start(START, 0x15000000, count=500)
        assert read_reg(reg.UC_MIPS_REG_PC) == END
        assert read_reg(reg.UC_MIPS_REG_S0) == ACTOR and read_reg(reg.UC_MIPS_REG_SP) == SP
        assert calls == expected, (kind, fuse, mode, override, calls)
        assert read(ACTOR+0x3C, 4) == pack("f", 8. if moving else 4.)
        assert read(ACTOR+0x65, 1) == bytes([final_holder])
        assert read(ACTOR+0x222, 1) == bytes([3 if held else 0])
        remaining = 0 if cancelled else fuse if explode else max(0, fuse-2)
        assert read(ACTOR+0x2E4, 4) == pack("I", remaining)
        flags = [read(HOLDER+off, 1)[0] for off in (0x104, 0x125, 0x1CA)]
        assert flags == ([0, 0, 1] if explode and held else [7, 7, 7])
        results.append((calls, read(ACTOR, 812), read(HOLDER, 812)))
    return results


def compile_raw(source):
    assert "GLOBAL_ASM" not in source.read_text()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "bomb.o"
        flags = """
            -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
            -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
            -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
            -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
            -O2 -g3 -mips2 -o32
        """.split()
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, source.relative_to(GAME)],
                       cwd=GAME, check=True)
        text, functions, refs = parse_object(GAME / obj)
    fn = functions["func_150C3230"]
    start = fn["value"]
    assert fn["size"] == SIZE
    code = bytearray(text[start:start+SIZE])
    count = 0
    for offset in range(0, SIZE, 4):
        for kind, name in refs.get(start+offset, []):
            address = int(name.split("_")[1], 16)
            word = int.from_bytes(code[offset:offset+4], "big")
            assert not word & 0xFFFF
            if kind == "R_MIPS_26":
                assert word == 0x0C000000
                word |= (address >> 2) & 0x3FFFFFF
            elif kind == "R_MIPS_HI16":
                word |= (address + 32768) >> 16
            else:
                assert kind == "R_MIPS_LO16"
                word |= address & 65535
            code[offset:offset+4] = pack("I", word)
            count += 1
    assert count == 25
    return bytes(code)



def check_native(source):
    """Check native callback order and the holder table's displaced base."""
    unit = source.read_text()
    start = unit.index("/* D_800CC028")
    end = unit.index("\n}", unit.index("void func_150C3230(struct127 *actor) {")) + 2
    body = unit[start:end]
    prefix = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
struct127 D_800CC2D0[26], actor;
u8 D_800BE616, D_800C35EA;
s32 D_800BE9E4 = 2;
void func_15058898(struct127 *, f32);
void func_1505B5F8(struct127 *, f32);
void func_1505E650(struct127 *, u16, f32, f32, f32, f32, s32);
void func_1508B20C(f32, f32, f32, f32);
void func_1506AC8C(struct127 *, s32, void *);
void func_15060F28(struct127 *, s32);
"""
    harness = """
_Static_assert(sizeof(BombEvent) == 20 && sizeof(BombHolderKind) == 812, "O32 layout");
static int calls, failed, animation, held, released;
static void record(int service) { calls = calls * 10 + service; }
void func_15059C84(struct127 *a) { record(1); }
void func_1505A770(struct127 *a) { record(2); }
void func_15058898(struct127 *a, f32 y) { record(3); }
void func_1505B5F8(struct127 *a, f32 speed) { record(4); }
void func_1505E650(struct127 *a, u16 id, f32 b, f32 c, f32 d, f32 e, s32 f) {
    if (id != animation) failed = 1;
    record(5);
}
void func_1507C324(struct127 *a, struct127 *holder) {
    if (holder != D_800CC2D0 + 2) failed = 1;
    record(6);
}
void func_1508B20C(f32 x, f32 y, f32 z, f32 r) {
    if (x != 1 || y != 2 || z != 3 || r != 900) failed = 1;
    record(7);
}
void func_1506AC8C(struct127 *a, s32 id, void *data) {
    BombEvent *event = data;
    if (id != (D_800BE616 ? 11 : 14) || event->owner != D_800CC2D0 + 1 ||
        event->x != 1 || event->y != 2 || event->z != 3 ||
        event->holderIndex != ((held && !released) ? 3 : 0)) failed = 1;
    record(8);
}
void func_15060F28(struct127 *a, s32 v) { record(9); }

static int run(void) {
    struct127 *holder = D_800CC2D0 + 2;
    for (int mode = 0; mode < 2; mode++)
    for (int kind = 0; kind < 5; kind++)
    for (int fuse = 0; fuse <= 4; fuse++)
    for (int override = 0; override < 2; override++) {
        calls = 0;
        D_800BE616 = mode;
        D_800C35EA = override;
        held = kind != 0;
        released = kind == 4 && fuse;
        holder->interaction_state = kind == 4 ? 5 : 0;
        holder->health = holder->immune = holder->stunned = 7;
        holder->unk84.uh = kind == 2 ? 505 : kind == 3 ? 507 : 0;
        animation = kind == 4 ? 1 : kind;
        actor.unk65 = held ? 3 : 0;
        actor.unk124 = 2;
        actor.unk2E4 = fuse;
        actor.x_position = 1;
        actor.y_position = 2;
        actor.z_position = 3;
        updateBombLifecycle(&actor);
        int explode = fuse && (fuse <= 2 || released || (!held && !mode && !override));
        int expected = held ? 123456 : 12345;
        if (explode) expected = expected * 100 + 89;
        else if (mode && fuse) expected = expected * 10 + 7;
        if (failed || calls != expected || holder->health != (explode && held ? 1 : 7)) return 1;
    }
    return 0;
}
"""
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "native"

        def run(opt, code):
            flags = ["-mstackrealign", "-fno-strict-aliasing", "-fno-builtin",
                     "-Wl,--defsym,D_800CC028=D_800CC2D0-680", "-x", "c", "-", "-o", exe]
            subprocess.run(native_command(opt) + flags, cwd=GAME.parent, check=True,
                           input=(prefix + code + harness + NATIVE_START).encode())
            return subprocess.run([exe], timeout=10).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, body) == 0
        for old, new in [("> D_800BE9E4", ">= D_800BE9E4"), ("health = 1", "health = 2"),
                         ("11 : 14", "12 : 14"), ("DEFAULT_HELD_ANIMATION = 1", "DEFAULT_HELD_ANIMATION = 0")]:
            assert run("-O2", body.replace(old, new)) == 1
    print("100 native bomb cases per profile, four mutations rejected")


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=GAME / "src/game_EF410.c")
    source = parser.parse_args().source.resolve()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == "func_150C3230" for row in csv.DictReader(stream))
    raw = compile_raw(source)
    retail = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    offset = ENTRY - 0x15000000 + 0x2D4B0
    code = retail[offset:offset+SIZE]
    assert len(code) == SIZE and code == linked[offset:offset+SIZE]
    expected = execute(retail, code)
    assert len(expected) == 400
    assert execute(retail, raw) == expected
    differences = [i for i in range(0, SIZE, 4) if raw[i:i+4] != code[i:i+4]]
    assert not differences, differences
    check_native(source)
    assert execute(linked, linked[offset:offset+SIZE]) == expected
    # A branch that repeats an idempotent delay slot can pass behavioral checks.
    # Retain the independent byte comparison above as well as negative controls.
    for pc in (0x150C3488, 0x150C352C, 0x150C3538, 0x150C3548, 0x150C355C):
        changed = bytearray(code)
        changed[pc-ENTRY+3] ^= 1
        try:
            execute(retail, bytes(changed))
        except AssertionError:
            continue
        raise AssertionError(f"Mutated instruction at {pc:08X} passed")
    print(len(expected), "bomb dispatch cases each for retail, raw IDO and linked, five mutations rejected")


if __name__ == "__main__":
    main()
