"""Verify raw, fitted and linked band emitters and the five 17CAF0 literal pairs."""
import csv
from itertools import product
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"
BASIS, ANGULAR = 0x1514FF44, 0x15150178
POOL = 0x800A5FF0


def images(tmp):
    checker = runpy.run_path(str(Path(__file__).with_name("verify-trail-factories.py")))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(l) for l in plan.splitlines() if l.endswith(" "+SOURCE) and "/cc -c " in l]
    raw = tmp / "bands.o"
    subprocess.run(cmd[:-2]+[raw, SOURCE], cwd=GAME, check=True)
    checker["check_pool"](raw)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    syms = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = {row["function"] for row in csv.DictReader(stream)}
    for entry, sites in [(BASIS, [0x1514FF2C, 0x151D0BC4]),
                         (ANGULAR, [0x150C2278, 0x150C27E8, 0x150FA770, 0x151D6BE0,
                                    0x151DC46C, 0x151DC684, 0x151DC830])]:
        jal = struct.pack(">I", 0x0C000000 | ((entry >> 2) & 0x03FFFFFF))
        for site in sites:
            pos = elf_slot_offset(elf, site, 4)
            off = site - 0x14FD2B50
            assert rom[off:off+4] == elf[pos:pos+4] == jal
    result = {}
    for entry, size, _, _ in checker["TARGETS"]:
        name = f"func_{entry:08X}"
        assert name not in guards
        code, refs = payload(raw, name)
        mapped = {i: [(t, "D_800A5FF0" if n == ".rodata" else n) for t, n in pairs]
                  for i, pairs in refs.items()}
        assert len(code) == size and (code, mapped) == payload(GAME / OBJ, name)
        linked = struct.pack(f">{size//4}I", *bound_blob(code, mapped, syms))
        off = entry - 0x14FD2B50
        pos = elf_slot_offset(elf, entry, size)
        assert linked == elf[pos:pos+size] == rom[off:off+size]
        result[entry] = linked
    pos = elf_slot_offset(elf, POOL, 20)
    off = POOL - 0x7FE5B540
    literals = rom[off:off+20]
    assert literals == elf[pos:pos+20]
    data = raw.read_bytes()
    base = data.index(literals)
    for index in range(5):
        corrupt = bytearray(data)
        corrupt[base+4*index+3] ^= 1
        raw.write_bytes(corrupt)
        try:
            checker["check_pool"](raw)
        except ValueError:
            continue
        raise AssertionError(index)
    print("Five raw slots and five literal corruption controls passed")
    return result, literals


def bits(value):
    return struct.unpack(">I", struct.pack(">f", value))[0]


def guest(entry, code, literals):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(entry, code)
    cpu.mem_write(POOL & 0x1FFFFFFF, literals)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    gate, integer, real, basis, angles, submit = helpers = (
        0x1514F6E8, 0x150ADA20, 0x150ADA68, 0x1514F808, 0x15143794, 0x151D9014)
    source, settings, stop = 0x30000, 0x60000, 0x151FFF00
    angular = entry == ANGULAR
    calls = []
    cpu.mem_write(source, struct.pack(">4h", -15, 7, 2, 3))

    def hook(m, pc, size, data):
        calls.append(pc)
        sp = m.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == stack - 184
        args = [m.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        args.extend(struct.unpack(">12I", m.mem_read(sp+16, 48)))
        vector = sp+168
        if pc == gate:
            assert args[0] == source
            m.reg_write(reg.UC_MIPS_REG_V0, accept)
        elif pc == integer:
            m.reg_write(reg.UC_MIPS_REG_V0, seed+calls.count(integer)-1)
        elif pc == real:
            val = [0.25, 0.5, 0.75, 0.125, 0.875][(calls.count(real)-1) % 5]
            m.reg_write(reg.UC_MIPS_REG_F0, bits(val))
        elif pc in (basis, angles):
            if angular:
                r = seed+1+4*(calls.count(angles)-1)
                assert args[:4] == [(-15+r%8) & 0xffffffff, 2+(r+1)%4, bits(12), vector]
            else:
                assert args[:3] == [source, bits(12), vector]
            m.mem_write(vector, struct.pack(">3f", 3, 4, 5))
        else:
            n = calls.count(submit)-1
            r = seed + (3+4*n if angular else 1+2*n)
            assert args == [settings, vector, 9, bits(24+n), 30+r%5, 100+(r+1)%6, bits(43),
                            1, bits(1.4), bits(1.4), 1, 0x12345678, 11, 0, channel, 55], args
            assert m.mem_read(vector, 12) == struct.pack(">3f", 3, 4, 5)
            m.mem_write(settings+28, struct.pack(">f", 21+n))

    for pc in helpers:
        cpu.mem_write(pc, bytes.fromhex("03e00008 00000000"))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    total = 0
    for channel, accept, phase in product(range(256), range(2), [0, 8]):
        seed = channel % 8
        stack = 0x100000 + phase
        calls.clear()
        packet = bytearray(64)
        struct.pack_into(">2h2f2h2f2B", packet, 12, 0, 3, 10, 8, 30, 4, 20, 8, 100, 5)
        struct.pack_into(">2f", packet, 40, 40, 4)
        packet[49], packet[56] = 9, 11
        for off in (52, 60):
            struct.pack_into(">f", packet, off, 0.5)
        cpu.mem_write(settings, bytes(packet))
        cpu.mem_write(stack+16, struct.pack(">I", 55))
        for i, value in enumerate([source, settings, 0x12345678, 0xABCD0000 | channel]):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(entry, stop, count=2000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        step = [integer, integer, real, angles] if angular else [real, basis]
        step += [real, integer, integer, real, real, real, submit]
        expected = [] if angular else [gate]
        if angular or accept:
            expected += [integer] + step*(seed % 4)
        assert calls == expected
        total += 1
    print(hex(entry), total, "MIPS cases passed")


HARNESS = r"""
static int seed, draws, reals, submits, ok, angular, failures, byte;
static f32 samples[] = {0.25f, 0.5f, 0.75f, 0.125f, 0.875f};
s32 func_1514F6E8(void *p) { return ok; }
s32 func_150ADA20(void) { return seed + draws++; }
f32 func_150ADA68(void) { return samples[reals++ % 5]; }
void func_1514F808(f32 *basis, f32 radius, f32 *out) {
    failures |= radius != 12;
    out[0] = 3; out[1] = 4; out[2] = 5;
}
void func_15143794(s16 first, s16 second, f32 radius, f32 *out) {
    int r = seed + 1 + 4*submits;
    failures |= first != -15+r%8 || second != 2+(r+1)%4;
    func_1514F808(0, radius, out);
}
void *func_151D9014(void *p, f32 *v, u8 selector, f32 a, s16 duration, u8 alpha,
                     f32 b, u8 c, f32 x, f32 y, u8 one, s32 ctx, u8 mode, u8 d, u8 channel, s32 extra) {
    int r = seed + (angular ? 3+4*submits : 1+2*submits);
    failures |= selector != 9 || a != 24+submits || b != 43 || duration != 30+r%5 ||
        alpha != 100+(r+1)%6 || !c || d || x != 1.4f || y != 1.4f || one != 1 ||
        ctx != 77 || extra != 55 || mode != 11 || channel != byte ||
        v[0] != 3 || v[1] != 4 || v[2] != 5;
    ((EffectEmitterSettings1514FF44 *)p)->valueBase1C = 21 + submits++;
    return 0;
}
static int run(void) {
    EffectEmitterSettings1514FF44 s = {
        .countRange=3, .radiusBase=10, .radiusRange=8, .durationBase=30, .durationRange=4,
        .alphaBase=100, .alphaRange=5, .valueRange20=8, .valueBase28=40, .valueRange2C=4,
        .selector=9, .mode38=11, .chance34=0.5f, .chance3C=0.5f
    };
    AngularEmitterDirection15150178 angles = {-15,7,2,3};
    CachedVectorBasis17CAF0 basis = {0};
    for (angular=0; angular<2; angular++)
    for (ok=0; ok<2; ok++)
    for (byte=0; byte<256; byte++) {
        draws = reals = submits = 0;
        seed = byte%8;
        s.valueBase1C = 20;
        if (angular) func_15150178(&angles, &s, 77, byte, 55);
        else func_1514FF44(&basis, &s, 77, byte, 55);
        int active = angular || ok, n = active ? seed%4 : 0;
        if (failures || submits != n || reals != 5*n || draws != active+n*(angular ? 4 : 2)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    source = text[:text.index("/* Build triangle vectors")]
    source += "s32 func_1514F6E8(void *); f32 func_150ADA68(void); void func_1514F808(f32 *, f32, f32 *);\n"
    source += text[text.index("/* IDO evaluates the draw arguments"):text.index("#undef BAND_ANGLES")]
    path, exe = tmp/"test.c", tmp/"test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("1.4f, 1.4f", "1.5f, 1.4f"),
                         ("first = (u32)func_150ADA20();", "first = (u32)func_150ADA20() + 1;"),
                         ("TRAIL_REAL(chance34) <", "TRAIL_REAL(chance34) >")]:
            assert old in source
            path.write_text(source.replace(old, new)+HARNESS+START)
            subprocess.run(native_command(opt)+["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("1024 native cases and three controls per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        codes, literals = images(tmp)
        for entry in (BASIS, ANGULAR):
            guest(entry, codes[entry], literals)
        native(tmp)
