"""Check midpoint motion callback 28 against the linked dispatcher and native C."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, DISPATCH, STOP = 0x151CEA20, 0x1513CFE4, 0x151FFF00
ACTOR, SP = 0x80120000, 0x801F0000
OWNER = "src/game/generated_1FA770.c"


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, rom[0x2275E0:0x255880])
    for addr, size in [(ENTRY, 140), (DISPATCH, 0x30C)]:
        off = elf_slot_offset(elf, addr, size)
        assert elf[off:off+size] == cpu.mem_read(addr, size)
    assert cpu.mem_read(0x89CB8 + 28*4, 4) == struct.pack(">I", ENTRY)
    read, write = cpu.reg_read, cpu.reg_write
    seen = []

    def enter(cpu, pc, *_):
        assert read(reg.UC_MIPS_REG_A0) == ACTOR
        seen.append(pc)

    cpu.hook_add(UC_HOOK_CODE, enter, begin=ENTRY, end=ENTRY)
    count = 0
    for accel, velocity, dt, progress, rate in product(
            (-0.25, 0., f32(0.105)), (-3., 0., f32(2.37)), (0., 0.125, 1., 3.),
            (-1., 0., f32(0.99), 1., 2.), (-1., 0., f32(0.94))):
        expected = bytearray(256)
        expected[0x70] = 28
        struct.pack_into(">I", expected, 0x10, 1)
        struct.pack_into(">f", expected, 0x38, -7.)
        struct.pack_into(">2f", expected, 0x40, accel, velocity)
        struct.pack_into(">2f", expected, 0x4C, rate, progress)
        cpu.mem_write(0x120000, bytes(expected))
        cpu.mem_write(0xBE9A4, struct.pack(">f", dt))
        position = -7.
        for tick in range(3):
            seen.clear()
            write(reg.UC_MIPS_REG_A0, ACTOR)
            write(reg.UC_MIPS_REG_SP, SP)
            write(reg.UC_MIPS_REG_RA, STOP)
            cpu.emu_start(DISPATCH, STOP, count=512)
            assert seen == [ENTRY] and read(reg.UC_MIPS_REG_PC) == STOP
            assert read(reg.UC_MIPS_REG_SP) == SP
            midpoint = f32(velocity + f32(f32(0.5 * accel) * dt))
            velocity = f32(velocity + f32(accel * dt))
            position = f32(position + f32(midpoint * dt))
            progress = min(1., f32(progress + f32(rate * dt)))
            for off, value in [(0x38, position), (0x44, velocity), (0x50, progress)]:
                struct.pack_into(">f", expected, off, value)
            assert cpu.mem_read(0x120000, 256) == expected, (count, tick)
            count += 1
    print("MIPS dispatcher ticks", count, flush=True)


def native():
    src = (GAME / OWNER).read_text()
    start = src.rindex("typedef struct {", 0, src.index("} MidpointMotion151CEA20;"))
    body = src[start:src.index("\n}", src.index("s32 func_151CEA20("))+2]
    code = '#include <ultra64.h>\nf32 D_800BE9A4;\n' + body
    code += r"""
#define OFFSET(field, n) _Static_assert(__builtin_offsetof(MidpointMotion151CEA20, field) == n, #field)
OFFSET(position, 0x38);
OFFSET(acceleration, 0x40);
OFFSET(velocity, 0x44);
OFFSET(rate, 0x4C);
OFFSET(progress, 0x50);
static int run(void) {
    MidpointMotion151CEA20 m = {0};
    for (int i = -16; i <= 16; ++i) for (int j = -8; j <= 8; ++j)
    for (int t = 0; t <= 8; ++t) {
        f32 v = i * 0.25f, a = j * 0.125f, dt = t * 0.25f, y = 10.0f;
        f32 progress = 0.75f, rate = (j - i) * 0.25f;
        D_800BE9A4 = dt;
        m.velocity = v;
        m.acceleration = a;
        m.position = y;
        m.rate = rate;
        m.progress = progress;
        for (int k = 0; k < 3; ++k) {
            f32 old = v;
            v += a * dt;
            y += (old + v) * 0.5f * dt;
            progress += rate * dt;
            if (progress > 1.0f) progress = 1.0f;
            if (func_151CEA20((u8 *)&m) != 1 || m.position != y || m.velocity != v ||
                m.progress != progress || m.acceleration != a || m.rate != rate) return 1;
        }
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path, exe = Path(folder)/"test.c", Path(folder)/"test"

        def run(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(code, opt) == 0
        for old, new in [("ordered->position =", "oldVelocity = motion->velocity; ordered->position ="),
                         ("motion->progress > 1.0f", "motion->progress < 1.0f"),
                         ("0.5f * acceleration", "1.0f * acceleration")]:
            assert old in body and run(code.replace(old, new), "-O2") == 1
    print("native 15147 ticks per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_151CEA20", 140, 2)]})
    guest()
    native()
