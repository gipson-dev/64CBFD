"""Verify the two direct trail submissions and their O32 argument packets."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

POINT, PRESET, EMIT = 0x151382E0, 0x151DBAA8, 0x15153F18


def guest():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    for addr, size in [(POINT, 324), (PRESET, 300), (EMIT, 672)]:
        pos = elf_slot_offset(elf, addr, size)
        off = addr - 0x14FD2B50
        assert elf[pos:pos+size] == rom[off:off+size]
        cpu.mem_write(addr, elf[pos:pos+size])

    for site, target in [(0x15138C40, POINT), (0x15138D04, POINT),
                         (0x15029564, PRESET), (0x15029B78, PRESET)]:
        pos = elf_slot_offset(elf, site, 4)
        off = site - 0x14FD2B50
        jal = struct.pack(">I", 0x0C000000 | ((target >> 2) & 0x03FFFFFF))
        assert elf[pos:pos+4] == rom[off:off+4] == jal

    pos, surface, stop = 0x30000, 0x60000, 0x151FFF00
    xyz = bytes.fromhex("7fc12345 80000000 3fc00000")
    cpu.mem_write(pos, xyz)
    cpu.mem_write(0xA4830, struct.pack(">5f", 1, 2, 3, 4, 5))
    cpu.mem_write(0xAB4C0, struct.pack(">4f", 6, 7, 8, 9))
    total = 0
    for entry, phase, group, kind, selector in product(
            [POINT, PRESET], [0, 8], [0, 255, 0x12345678, 0xffffffff],
            [0, 1, 19, 99], [0, 1, 2, 255]):
        sp = 0x100000 + phase
        cpu.mem_write(sp-128, b"\xa5"*160)
        cpu.mem_write(sp+16, struct.pack(">I", 0x12345678))
        cpu.mem_write(0xA3FE6+16*kind, bytes([selector]))
        by_type = entry == POINT
        args = [pos, kind if by_type else kind-10, surface if by_type else selector, group]
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(entry, stop if by_type and selector == 2 else EMIT, count=100)
        total += 1
        if by_type and selector == 2:
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
            continue
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == EMIT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp-112
        passed = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        assert passed == [sp-76, sp-68, surface if by_type else 0, group & 255]
        assert cpu.mem_read(sp-96, 4) == bytes.fromhex("12345678")
        if by_type:
            angles, floats = (-63, 78), (1, 2, 3, 4, 4, 9)
            counts, flag, chance = (18, 7, 3, 3, 20, 30), int(selector == 1), 5
        else:
            angles, floats = (-64, 46), (5.5, 6, 7, 8, 10, 9)
            counts, flag, chance = (kind-10, 0, 3, 2, 30, 30), selector, 0.5
        expected = struct.pack(">4h", 0, 255, *angles) + xyz
        expected += struct.pack(">6f8hB", *floats, *counts, 155, 100, flag)
        expected += b"\xa5"*3 + struct.pack(">f2hi", chance, 16, 15, 0)
        assert cpu.mem_read(sp-76, 76) == expected
        cpu.emu_start(cpu.reg_read(reg.UC_MIPS_REG_RA), stop, count=6)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
    print(total, "MIPS cases passed")


HARNESS = r"""
u8 D_800A3FE6[320];
f32 D_800A4830=1, D_800A4834=2, D_800A4838=3, D_800A483C=4, D_800A4840=5;
f32 D_800AB4C0=6, D_800AB4C4=7, D_800AB4C8=8, D_800AB4CC=9;
static int calls, fail, flag, byte;
void func_15153F18(void *angles, void *settings, s32 surface, u32 channel, s32 context) {
    calls++;
    fail |= channel != (u32)byte || context != 123;
    if (surface) {
        AngularTrailInput *a = angles;
        LocalizedTrailInput *s = settings;
        fail |= a->secondAngleRange != 78 || s->selector != (flag == 1) ||
                s->position.y != -2 || s->countBase != 18 || s->opaqueChance != 5;
    } else {
        AngularTrailInput151DBAA8 *a = angles;
        LocalizedTrailInput151DBAA8 *s = settings;
        fail |= a->secondAngleBase != -64 || s->selector != flag ||
                s->position.unk4 != -2 || s->countBase != -7 || s->radiusRange != 9;
    }
}
static int run(void) {
    vertex pos = {1,-2,3};
    struct17 point = {1,-2,3};
    for (flag=0; flag<4; flag++) for (byte=0; byte<256; byte++) {
        calls = 0;
        D_800A3FE6[16] = flag;
        func_151382E0(&pos, 1, (struct ActorEffectSurface *)&pos, byte, 123);
        if (calls != (flag != 2)) return 1;
        func_151DBAA8(&point, -7, flag, byte, 123);
        if (fail || calls != 1+(flag != 2)) return 1;
    }
    return 0;
}
"""


def native():
    source = '#include "game/angular_trail.h"\n#include "structs.h"\nstruct ActorEffectSurface;\n'
    for owner, marker, name in [("161520", "/* Point effect descriptor", "151382E0"),
                                ("2062D0", "/* Localized trail preset", "151DBAA8")]:
        text = (GAME / f"src/game_{owner}.c").read_text()
        start = text.index(marker)
        end = text.index("\n}", text.index("void func_"+name, start))
        source += text[start:end+2] + "\n"
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path, exe = Path(tmp)/"test.c", Path(tmp)/"test"
        for opt in ("-O0", "-O2", "-O3"):
            for old, new in [("", ""), ("16] != 2", "16] != 3"), ("= count;", "= count + 1;")]:
                assert old in source
                path.write_text(source.replace(old, new) + HARNESS + START)
                subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
                assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("1024 paired native cases and two controls per profile passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    check_compiler({"build/src/game_161520.c.o": [("func_151382E0", 324, 13)],
                    "build/src/game_2062D0.c.o": [("func_151DBAA8", 300, 9)]})
    guest()
    native()
