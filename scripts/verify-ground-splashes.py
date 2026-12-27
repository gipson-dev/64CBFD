"""Check ground splashes bindings, draw order and surface filtering."""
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

NAME = "func_15136404"
ENTRY, POOL = 0x15136404, 0x800A460C
OBJ = "build/src/game_161520.c.o"
SOURCE = "src/game/translation_units/ground_splashes.c"


def images(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert [int(r["offset"], 0) for r in csv.DictReader(stream) if r["function"] == NAME] == [108, 168]
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.replace(" && ", "\n").splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    raw = tmp / "splash.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 660
    code = bytearray(code)
    for offset, old, new in [(108, 0x460C3582, 0x460C3502), (168, 0x46163582, 0x46143582)]:
        assert struct.unpack_from(">I", code, offset)[0] == old and offset not in refs
        struct.pack_into(">I", code, offset, new)
    mapped = {i: [(kind, "D_800A4618" if s == ".rodata" else s) for kind, s in pairs]
              for i, pairs in refs.items()}
    assert payload(GAME / OBJ, NAME) == (code, mapped)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def checked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        off = addr - (0x14FD2B50 if addr < 0x80000000 else 0x7FE5B540)
        assert elf[pos:pos+size] == rom[off:off+size]
        return elf[pos:pos+size]

    assert checked(0x1502872C, 8) == bytes.fromhex("0d44d901 24070001")
    pool = checked(POOL, 16)
    assert sections(raw)[".rodata"][1][:4] == pool[12:] == struct.pack(">f", 5000)
    return checked(ENTRY, 660), pool


def guest(code, pool):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(POOL & 0x1FFFFFFF, pool)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    stack, stop = 0x100000, 0x151FFF00
    actor = 0x50000
    cpu.mem_write(actor+20, struct.pack(">fff", 10, 20, 30))
    rand, draw, init, polar, probe, splash = helpers = (
        0x150ADA20, 0x150ADA68, 0x1504715C, 0x15143874, 0x15046C80, 0x151D9B8C)
    calls = []

    def bits(value):
        return struct.unpack(">I", struct.pack(">f", value))[0]

    def hook(m, pc, size, data):
        calls.append(pc)
        args = [m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = m.reg_read(reg.UC_MIPS_REG_SP)
        args.extend(struct.unpack(">14I", m.mem_read(sp+16, 56)))
        result = 0
        if pc == rand:
            result = 513
        elif pc == draw:
            m.reg_write(reg.UC_MIPS_REG_F0, bits(0.5))
        elif pc == init:
            assert args[:2] == [sp+180, actor]
        elif pc == polar:
            assert args[:4] == [1, bits(radius/2), sp+168, sp+176]
            for ptr, value in zip(args[2:4], [2, -4]):
                m.mem_write(ptr, struct.pack(">f", value))
        elif pc == probe:
            assert args[:4] == [sp+168, 0, bits(-4980), sp+180]
            assert struct.unpack(">fff", m.mem_read(args[0], 12)) == (12, 520, 26)
            m.mem_write(sp+180, struct.pack(">f", 15))
            m.mem_write(sp+209, bytes([state]))
            result = hit
        elif pc == splash:
            assert args[:5] == [0, bits(20), 108, sp+184, sp+156]
            assert struct.unpack(">fff", m.mem_read(args[4], 12)) == (12, 15, 26)
            assert args[5:11] == [511, 1, 1, 0, 253, 1]
        m.reg_write(reg.UC_MIPS_REG_V0, result)

    for addr in helpers:
        cpu.mem_write(addr, bytes.fromhex("03e00008 00000000"))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    total = 0
    cases = [(0, 0), (34, 0), (35, 1), (64, 3), (100, 8)]
    for obj, (radius, n), hit, state in product([0, actor], cases, range(2), [2, 3, 4]):
        calls.clear()
        for i, v in enumerate([obj, bits(radius), 0xABCD00FD, 1]):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, v)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(ENTRY, stop, count=5000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        step = [rand, draw, polar, probe] + ([draw, rand, rand, splash] if hit and state != 3 else [])
        assert calls == ([draw, init] + step*n if obj else [])
        total += 1
    print(total, "guest cases passed")


HARNESS = r"""
f32 D_800A460C = 3.1415927f, D_800A4610 = 305, D_800A4614 = 0.000001f;
static int state, hit, marks, probes, failures;
static s32 expected;
s32 func_150ADA20(void) { return 513; }
f32 func_150ADA68(void) { return 0.5f; }
void func_1504715C(HeightResult71820 *g, struct HeightActor71820 *actor) { expected = (s32)g->vertices; }
void func_15143874(s16 angle, f32 radius, f32 *x, f32 *z) {
    failures += angle != 1 || radius != 32;
    *x = 2; *z = -4;
}
s32 func_15046C80(f32 *p, u16 mask, f32 depth, HeightResult71820 *g) {
    probes++;
    failures += mask || depth != -4980 || p[0] != 12 || p[1] != 520 || p[2] != 26;
    g->height = 15; g->state = state;
    return hit;
}
void func_151D9B8C(u8 a, f32 b, u8 c, s32 d, struct17 *p, s16 life, u8 e, u8 f, u8 g, u8 h, s32 i) {
    marks++;
    failures += a || b != 20 || c != 108 || d != expected || life != 511 ||
        e != 1 || f != 1 || g || h != 253 || i != 1 || p->unk0 != 12 || p->unk4 != 15 || p->unk8 != 26;
}
static int run(void) {
    f32 actor[8] = {0,0,0,0,0,10,20,30};
    for (state = 2; state <= 4; state++)
    for (hit = 0; hit <= 1; hit++) {
        probes = marks = 0;
        func_15136404((u8 *)actor, 64, 253, 1);
        if (failures || probes != 3 || marks != (hit && state != 3 ? 3 : 0)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    path, exe = tmp / "test.c", tmp / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("state != 3", "state != 4"), ("5000.0f", "4000.0f"),
                         ("+ 400U", "+ 401U")]:
            assert old in source
            path.write_text(source.replace(old, new) + HARNESS + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(old != new), (old, opt)
    print("6 native cases and three controls per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(*images(Path(folder)))
        native(Path(folder))
