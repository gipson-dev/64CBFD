"""Check burst effect method 2 against the linked dispatcher and native C."""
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

ENTRY, DISPATCH, STOP = 0x1515B994, 0x15154C90, 0x151FFF00
ACTOR, SP = 0x80120000, 0x801F0000
OWNER = "src/game/generated_188440.c"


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
    for addr, size in [(ENTRY, 124), (DISPATCH, 240), (0x1515B674, 800)]:
        off = elf_slot_offset(elf, addr, size)
        assert elf[off:off+size] == cpu.mem_read(addr, size)
    assert cpu.mem_read(0x8ACC8 + 2*4, 4) == struct.pack(">I", ENTRY)
    read, write = cpu.reg_read, cpu.reg_write
    seen = []

    def enter(cpu, pc, *_):
        assert read(reg.UC_MIPS_REG_A0) == ACTOR
        seen.append(pc)

    cpu.hook_add(UC_HOOK_CODE, enter, begin=ENTRY, end=ENTRY)
    count = 0
    for accel, velocity, dt, base, scale, extent in product(
            (-0.25, 0., f32(0.105)), (-3., 0., f32(2.37)), (0., 0.125, 1., 3.),
            (0., f32(4.89), 20.), (-1., 0., f32(0.94)), (-55., 100.)):
        expected = bytearray([0xA5]*256)
        expected[0x68] = 0xB2
        struct.pack_into(">H", expected, 0x24, 0)
        struct.pack_into(">f", expected, 0x14, -7.)
        struct.pack_into(">f", expected, 0x1C, extent)
        struct.pack_into(">4f", expected, 0x74, accel, velocity, base, scale)
        cpu.mem_write(0x120000, bytes(expected))
        cpu.mem_write(0xBE9A4, struct.pack(">f", dt))
        y = -7.
        for tick in range(3):
            seen.clear()
            write(reg.UC_MIPS_REG_A0, ACTOR)
            write(reg.UC_MIPS_REG_SP, SP)
            write(reg.UC_MIPS_REG_RA, STOP)
            cpu.emu_start(DISPATCH, STOP, count=256)
            assert seen == [ENTRY] and read(reg.UC_MIPS_REG_PC) == STOP
            assert read(reg.UC_MIPS_REG_SP) == SP and read(reg.UC_MIPS_REG_V0) == 1
            old = velocity
            y = f32(y + f32(f32(old * dt) + f32(f32(0.5 * accel) * dt)))
            velocity = f32(old + f32(accel * dt))
            height = f32(base + f32(f32(scale * f32(old + velocity)) * 0.5))
            for off, value in [(0x14, y), (0x78, velocity), (0x1C, height)]:
                struct.pack_into(">f", expected, off, value)
            assert cpu.mem_read(0x120000, 256) == expected, (count, tick)
            count += 1
    print("MIPS dispatcher ticks", count, flush=True)


def native():
    src = (GAME / OWNER).read_text()
    payload_end = src.index("} BurstPayload1515B674;") + len("} BurstPayload1515B674;")
    payload = src[src.rindex("typedef struct {", 0, payload_end):payload_end]
    start = src.rindex("typedef struct {", 0, src.index("} BurstEffect1515B994;"))
    body = src[start:src.index("\n}", src.index("s32 func_1515B994("))+2]
    code = '#include <ultra64.h>\nf32 D_800BE9A4;\n' + payload + "\n" + body
    code += r"""
#define OFFSET(field, n) _Static_assert(__builtin_offsetof(BurstEffect1515B994, field) == n, #field)
OFFSET(y, 0x14);
OFFSET(halfHeight, 0x1C);
OFFSET(motion.acceleration, 0x74);
OFFSET(motion.velocity, 0x78);
OFFSET(motion.baseExtent, 0x7C);
OFFSET(motion.extentScale, 0x80);
static int run(void) {
    BurstEffect1515B994 b = {0};
    for (int i = -16; i <= 16; ++i) for (int j = -8; j <= 8; ++j)
    for (int t = 0; t <= 8; ++t) {
        f32 v = i * 0.25f, a = j * 0.125f, dt = t * 0.25f, y = 10.0f;
        D_800BE9A4 = dt;
        b.motion.velocity = v;
        b.motion.acceleration = a;
        b.motion.baseExtent = 7.0f;
        b.motion.extentScale = 1.5f;
        b.y = y;
        b.halfHeight = -100.0f;
        for (int k = 0; k < 3; ++k) {
            f32 old = v;
            y += (v + a * 0.5f) * dt;
            v += a * dt;
            if (func_1515B994((u8 *)&b) != 1 || b.y != y || b.motion.velocity != v ||
                b.halfHeight != 7.0f + (v + old) * 0.75f || b.motion.baseExtent != 7.0f) return 1;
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
        for old, new in [("burst->motion.baseExtent", "burst->halfHeight"),
                         ("velocity + oldVelocity", "velocity - oldVelocity"),
                         ("0.5f * acceleration", "1.0f * acceleration")]:
            assert old in body and run(code.replace(old, new), "-O2") == 1
    print("native 15147 ticks per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_1515B994", 124, 2)],
                    "build/src/game/generated_17CAF0.c.o": [("func_15154C90", 240, 5)]})
    guest()
    native()
