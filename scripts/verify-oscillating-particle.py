"""Verify the oscillating particle constructor and its two remaining guard groups."""
from itertools import product
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x151DB5D0
NAME = "func_151DB5D0"
SOURCE = "src/game_2062D0.c"
OBJ = "build/" + SOURCE + ".o"


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    obj = tmp / "particle.o"
    subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OBJ, NAME)
    assert len(raw) == len(fitted) == 940 and len(refs) == 22 and refs == bindings
    assert raw[:4].hex() == "27bdff40"
    differences = {i: (raw[i:i+4].hex(), fitted[i:i+4].hex())
                   for i in range(0, 940, 4) if raw[i:i+4] != fitted[i:i+4]}
    assert differences == {
        0x298: ("afa90028", "afa90020"), 0x2A8: ("8fa90028", "8fa90020"),
        0x2C8: ("00001025", "00001825"), 0x2CC: ("24020001", "24030001"),
        0x2DC: ("24031000", "24021000"), 0x2E0: ("00001825", "00001025"),
        0x2E4: ("0062c825", "0043c825"),
    }, differences
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 940)
    rom = (GAME / "conker.us.bin").read_bytes()
    assert elf[pos:pos+940] == rom[0x208A80:0x208E2C]
    return raw, fitted, elf[pos:pos+940]


def guest(images):
    # Execute the RNG call's spill delay slot separately, then inject its result.
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x20000)
    for n, code in enumerate(images):
        pc, sp = 0x10000 + n * 4096, 0x20000
        cpu.mem_write(pc, code)
        for life, osc, first, second in product((-32768, -1, 0, 1, 32767), (0, 1, 255), (0, 128), (0, 1)):
            cpu.mem_write(sp, bytes([0x55]) * 256)
            cpu.mem_write(sp + 0xDE, struct.pack(">h", life))
            cpu.mem_write(sp + 0xEF, bytes([osc]))
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_T1, first)
            cpu.emu_start(pc + 0x298, pc + 0x29C, count=2)
            cpu.reg_write(reg.UC_MIPS_REG_T1, 0xBAD)
            cpu.reg_write(reg.UC_MIPS_REG_V0, second)
            cpu.emu_start(pc + 0x29C, pc + 0x2F8, count=32)
            expected = first | (second << 6) | 6 | (life != -1) | (4096 if osc else 0)
            # Unicorn may report the last executed instruction or the stop address.
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) in (pc + 0x2F4, pc + 0x2F8)
            assert cpu.reg_read(reg.UC_MIPS_REG_T2) == expected


HARNESS = r"""
static int draws, floats, mask, success, flags, ticks, period;
static u8 storage[256];
f32 D_800AB4B4, D_800AB4B8, D_800AB4BC;
static void color(struct218 *c) { *c = (struct218){0}; }
void (*D_8008FD38[])(struct218 *) = {color};
s32 func_150ADA20(void) { return (mask >> draws++) & 1; }
f32 func_150ADA68(void) { floats++; return 0.5f; }
void *func_15130280(void *ptr, u8 count, void *surface, s32 size, u8 channel, s32 context) {
    SprayParticle *p = ptr;
    flags = p->renderFlags;
    ticks = p->lifetime;
    period = p->field22;
    return success ? storage : 0;
}
static int run(void) {
    struct17 point = {0};
    int lives[] = {-32768, -1, 0, 1, 32767};
    for (int j = 0; j < 5; j++)
    for (int osc = 0; osc < 2; osc++)
    for (int damp = 0; damp < 2; damp++)
    for (success = 0; success < 2; success++)
    for (int bits = 0; bits < 4; bits++) {
        int life = lives[j];
        draws = floats = 0;
        mask = bits << (osc * 3);
        storage[0xA8] = 99;
        void *result = func_151DB5D0(0, &point, &point, 1, 1, damp, 0, life, 255, 0, 0, osc, 1, 2);
        int expected = 0x84CE06 | (life != -1) | (osc << 12) | ((bits & 1) << 7) | ((bits & 2) << 5);
        if (result != (success ? storage : 0) || flags != expected || draws != 2 + osc * 3 ||
            floats != osc * 3 || ticks != (life == -1 ? 300 : life) || period != (life == -1 ? 1 : life) ||
            storage[0xA8] != (success ? osc | (!damp << 1) : 99)) return 1;
    }
    return 0;
}
"""


def native(tmp):
    s = (GAME / SOURCE).read_text()
    def block(a, b):
        start = s.index(a)
        return s[start:s.index(b, start)+len(b)]
    source = s[:s.index("typedef struct {\n")] + block("typedef struct {\n    u32 flags, field04;", "} SprayParticle;")
    source += "\n#define memcpy __builtin_memcpy\nvoid *func_15130280(void *, u8, void *, s32, u8, s32);\n"
    source += block("typedef struct {\n    u8 flags, retained01[3];", "    return created;\n}")
    path, exe = tmp / "test.c", tmp / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("flagBit = lifetime == -1", "flagBit = lifetime == 1"),
                         ("flagBit | motionBit", "motionBit"), ("0x1000 : 0", "0x2000 : 0")]:
            assert old in source
            path.write_text(source.replace(old, new) + HARNESS + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        tmp = Path(directory)
        native(tmp)
        guest(images(tmp))
        print("235 words, 60 flag cases per image, 160 native cases and three controls per profile passed")
