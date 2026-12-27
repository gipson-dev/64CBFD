"""Check directional impact burst bindings, draw order and surface filtering."""
import csv
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_15136F50"
ENTRY, POOL = 0x15136F50, 0x800A4634
OBJ = "build/src/game_161520.c.o"
SOURCE = "src/game/translation_units/impact_burst.c"


def images(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.replace(" && ", "\n").splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    raw = tmp / "impact.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 1728 and len(refs) == 49
    mapped = {i: [(kind, "D_800A4634" if s == ".rodata" else s) for kind, s in pairs]
              for i, pairs in refs.items()}
    assert payload(GAME / OBJ, NAME) == (code, mapped)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def checked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        off = addr - (0x14FD2B50 if addr < 0x80000000 else 0x7FE5B540)
        assert elf[pos:pos+size] == rom[off:off+size]
        return elf[pos:pos+size]

    for site in [0x151377F8, 0x15137824]:
        assert checked(site, 4) == struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    pool = checked(POOL, 28)
    assert sections(raw)[".rodata"][1][:24] == pool[:24]
    assert struct.unpack_from(">f", pool, 24)[0] == 1999
    return checked(ENTRY, 1728), pool


def guest(code, pool):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(POOL & 0x1FFFFFFF, pool)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    stack, stop = 0x100000, 0x151FFF00
    basis, rand, draw, primary, polar, particle, scatter, trace, accept, splash = helpers = (
        0x15137C64, 0x150ADA20, 0x150ADA68, 0x151DC034, 0x15143874,
        0x151DB5D0, 0x151DA6F8, 0x150AC9C0, 0x15145C90, 0x151D9B8C)
    calls = []

    def bits(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def hook(m, pc, size, data):
        calls.append(pc)
        args = [m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = m.reg_read(reg.UC_MIPS_REG_SP)
        args.extend(struct.unpack(">14I", m.mem_read(sp+16, 56)))
        result = 0
        if pc == basis:
            assert args[5:8] == [0x40000, 0x50000, 0x60000]
            for i, ptr in enumerate(args[:5]):
                m.mem_write(ptr, struct.pack(">fff", i+1, i+2, i+3))
            result = mode
        elif pc == rand:
            result = seed
        elif pc == draw:
            m.reg_write(reg.UC_MIPS_REG_F0, bits(0.5))
        elif pc == primary:
            assert args[1:7] == [bits(288), seed % 101 + 155, (seed & 7)+15, kind, 9, 27]
        elif pc == polar:
            assert args[0] == seed & 255
            assert args[1] in [bits(25), bits(7), bits(70)]
            for ptr in args[2:4]:
                m.mem_write(ptr, bytes(4))
        elif pc == particle:
            assert args[0] == kind and args[3] == bits(160)
            assert args[7:14] == [seed % 31+30, seed % 156+100, 46, 5, 0, 9, 27]
        elif pc == scatter:
            assert args[3] == seed % 6+8 and args[11:18] == [kind, 0, 16, 15, 0, 9, 27]
        elif pc == trace:
            assert args[7] == sp+184
            m.mem_write(args[7], b"TEST")
            for i, ptr in enumerate(args[8:11]):
                m.mem_write(ptr, struct.pack(">f", i+10))
            m.mem_write(args[11], struct.pack(">f", 1999 if gate == 3 else 1998))
            m.mem_write(args[12], struct.pack(">I", 42))
            result = int(gate != 1)
        elif pc == accept:
            assert args[0] == 42
            result = int(gate != 2)
        else:
            assert args[0:3] == [kind, bits(33), seed % 156+100]
            assert args[3] == sp+184 and m.mem_read(args[3], 4) == b"TEST"
            assert struct.unpack(">fff", m.mem_read(args[4], 12)) == (10, 11, 12)
            assert args[5:11] == [seed % 101+100, 1, 1, 1, 9, 27]
        m.reg_write(reg.UC_MIPS_REG_V0, result)

    for addr in helpers:
        cpu.mem_write(addr, bytes.fromhex("03e00008 00000000"))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    total = 0
    for mode, kind, gate, seed in product(range(3), range(2), range(5), [0, 1, 2, 255]):
        calls.clear()
        cpu.mem_write(0xBE616, bytes([int(gate != 0)]))
        cpu.mem_write(stack+16, struct.pack(">II", 9, 27))
        for i, v in enumerate([0x40000, 0x50000, 0x60000, kind]):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, v)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.emu_start(ENTRY, stop, count=8000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        expected = [basis]
        n = (seed & 3)+4
        if mode:
            expected += [draw, rand, rand, primary, rand]
            expected += [draw, rand, draw, polar, draw, draw, rand, rand, particle]*n
        if mode == 1:
            expected += [rand] + [rand, draw, polar, rand, draw, rand, scatter]*n
            if gate:
                path = [rand, draw, polar, trace]
                if gate >= 2:
                    path += [accept]
                if gate == 4:
                    path += [draw, rand, rand, splash]
                expected += [rand] + path*(n-1)
        assert calls == expected, (mode, kind, gate, seed, calls[:18])
        total += 1
    print(total, "guest cases passed")


HARNESS = r"""
u8 D_800BE616;
f32 D_800A464C = 1999.0f;
static int mode, kind, gate, seed, failures, primary, particles, extras, traces, marks;
static void *surface;

s32 func_150ADA20(void) { return seed; }
f32 func_150ADA68(void) { return 0.5f; }
s32 func_15137C64(struct17 *a, struct17 *b, struct17 *c, struct17 *d, struct17 *e,
                  struct17 *f, struct17 *g, struct17 *h) {
    *a = *b = *c = *d = *e = (struct17){1, 2, 3};
    return mode;
}
void func_15143874(s16 angle, f32 radius, f32 *x, f32 *y) {
    if (angle != seed || (radius != 25 && radius != 7 && radius != 70)) failures++;
    *x = *y = 0;
}
void func_151DC034(void *p, f32 size, u8 alpha, s16 life, u8 k, u8 slot, s32 ctx) {
    primary++;
    if (size != 288 || k != kind || slot != 9 || ctx != 27) failures++;
}
void *func_151DB5D0(u8 k, const struct17 *end, const struct17 *v, f32 size,
                    f32 a, f32 b, f32 c, s16 life, u8 alpha, s16 d, s16 e, u8 f, u8 slot, s32 ctx) {
    particles++;
    if (k != kind || size != 160 || life != seed % 31+30 || slot != 9 || ctx != 27) failures++;
    return NULL;
}
u8 *func_151DA6F8(void *a, void *b, f32 c, s16 life, u8 d, f32 e, s32 f, u8 g,
                  f32 h, f32 i, u8 j, u8 k, s32 l, s16 m, s16 n, s32 o, u8 slot, s32 ctx) {
    extras++;
    if (k != kind || life != seed % 6+8 || slot != 9 || ctx != 27) failures++;
    return NULL;
}
s32 func_150AC9C0(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, s32 g, void *out,
                  f32 *x, f32 *y, f32 *z, f32 *distance, s32 *material, s32 h, f32 i) {
    traces++;
    surface = out;
    *(u32 *)out = 0x1234;
    *x = 10; *y = 11; *z = 12;
    *distance = gate == 3 ? 1999 : 1998;
    *material = 42;
    return gate != 1;
}
u8 func_15145C90(s32 material) {
    if (material != 42) failures++;
    return gate != 2;
}
void func_151D9B8C(u8 k, f32 size, u8 alpha, s32 addr, struct17 *p, s16 life,
                   u8 a, u8 b, u8 c, u8 slot, s32 ctx) {
    marks++;
    if ((void *)addr != surface || *(u32 *)surface != 0x1234 || p->unk0 != 10 ||
        p->unk4 != 11 || p->unk8 != 12 || k != kind || size != 33 || slot != 9 || ctx != 27)
        failures++;
}

static int run(void) {
    int values[] = {0, 1, 2, 255};
    struct17 p = {0};
    for (mode = 0; mode < 3; mode++)
    for (kind = 0; kind < 2; kind++)
    for (gate = 0; gate < 5; gate++)
    for (int j = 0; j < 4; j++) {
        seed = values[j];
        int n = (seed & 3)+4;
        primary = particles = extras = traces = marks = 0;
        D_800BE616 = gate != 0;
        func_15136F50(&p.unk0, &p.unk0, &p.unk0, kind, 9, 27);
        if (failures || primary != !!mode || particles != (mode ? n : 0) ||
            extras != (mode == 1 ? n : 0) || traces != (mode == 1 && gate ? n-1 : 0) ||
            marks != (mode == 1 && gate == 4 ? n-1 : 0)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    path, exe = tmp / "test.c", tmp / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("distance <", "distance <="), ("result == 2", "result == 1"),
                         ("(s32)surfaceAddress, &point", "(s32)(surface + 1), &point")]:
            assert old in source
            path.write_text(source.replace(old, new) + HARNESS + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(old != new), (old, opt)
    print("120 native cases and three controls per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(*images(Path(folder)))
        native(Path(folder))
