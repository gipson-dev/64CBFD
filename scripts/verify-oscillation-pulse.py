"""Verify particle update 23 through the retail callback table and native C."""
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

ENTRY, CALL, STOP = 0x151B8BE0, 0x15130A0C, 0x15130A50
ACTOR, SP = 0x80120000, 0x801F0000
OWNER = "src/game/generated_1E5FF0.c"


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
    for addr, size in [(ENTRY, 116), (CALL, STOP-CALL), (0x15144B68, 96),
                       (0x151D9450, 228), (0x151423D8, 108)]:
        off = elf_slot_offset(elf, addr, size)
        assert elf[off:off+size] == cpu.mem_read(addr, size)
    assert cpu.mem_read(0x89760 + 23*4, 4) == struct.pack(">I", ENTRY)
    table = struct.unpack(">65f", cpu.mem_read(0x9A220, 260))
    read, write = cpu.reg_read, cpu.reg_write
    trace = []

    def hook(cpu, pc, *_):
        trace.append(pc)
        if pc in (ENTRY, 0x151D9450):
            assert read(reg.UC_MIPS_REG_A0) == ACTOR
            assert read(reg.UC_MIPS_REG_A1) == SP + 0x48
        if pc == ENTRY + 24:
            wave, = struct.unpack(">f", struct.pack(">I", read(reg.UC_MIPS_REG_F0) & 0xFFFFFFFF))
            waves.append(wave)

    sites = [ENTRY, 0x15047D60, ENTRY + 24, 0x15144B68, 0x151D9450]
    for pc in sites:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def scale(phase, amplitude):
        angle = (phase - 64) & 255
        index = angle & 63
        value = table[64-index if angle & 64 else index]
        return f32(2 + f32(amplitude * (-value if 64 <= angle < 192 else value)))

    count = 0
    tau = f32(6.2831855)
    for phase, rate, dt, frozen, tick in product(
            (-13., -1., 0., 1.25, tau, 15.), (-2., 0., 3.5), (0., 0.25, 2.), (0, 1), (1, 4)):
        particle = bytearray(256)
        particle[0x72], particle[0xC1] = 23, frozen
        struct.pack_into(">4f", particle, 0x58, phase, 4., rate, -3.)
        struct.pack_into(">fBBbbff", particle, 0xA8, 2., 253, 1, 3, -4, 0.5, 0.75)
        cpu.mem_write(0x120000, bytes(particle))
        cpu.mem_write(0xBE9A4, struct.pack(">f", dt))
        cpu.mem_write(0xBE9E4, struct.pack(">I", tick))
        write(reg.UC_MIPS_REG_A0, ACTOR)
        write(reg.UC_MIPS_REG_A3, 0)
        write(reg.UC_MIPS_REG_SP, SP)
        trace.clear()
        waves = []
        cpu.emu_start(CALL, STOP, count=3000)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        assert read(reg.UC_MIPS_REG_V0) == 1 and read(reg.UC_MIPS_REG_A3) == 0
        assert trace == sites
        angle = f32(phase + f32(rate * dt))
        while angle > tau:
            angle = f32(angle - tau)
        while angle < 0:
            angle = f32(angle + tau)
        struct.pack_into(">f", particle, 0x44, f32(4 + f32(-3 * waves[0])))
        struct.pack_into(">f", particle, 0x58, angle)
        if not frozen:
            x, y = (253 + tick*3) & 255, (1 - tick*4) & 255
            particle[0xAC:0xAE] = bytes((x, y))
            struct.pack_into(">ff", particle, 0x38, scale(x, 0.5), scale(y, 0.75))
        actual = cpu.mem_read(0x120000, 256)
        assert actual == particle, (count, [i for i in range(256) if particle[i] != actual[i]])
        count += 1
    print("connected guest cases", count, flush=True)


def native():
    source = (GAME / OWNER).read_text()
    start = source.index("struct PulseOwner151D9450;")
    body = source[start:source.index("\n}", start)+2]
    code = '#include "particle_update.h"\nf32 D_800BE9A4;\nf32 func_15144B68(f32);\n' + body
    code += r"""
static Particle151303EC actor;
static Vec151303EC previous;
static int step, status;
static f32 angle, output, advanced;
f32 sinf(f32 x) {
    if (step == 0 && x == angle) step = 1;
    return x * 0.25f;
}
f32 func_15144B68(f32 x) {
    if (step == 1 && x == advanced && actor.velocity.x == x && actor.pos.y == output) step = 2;
    return x - 1.0f;
}
s32 func_151D9450(struct PulseOwner151D9450 *owner, void *ctx) {
    if (step == 2 && (void *)owner == &actor && ctx == &previous && actor.velocity.x == advanced - 1.0f)
        step = 3;
    return status;
}
static int run(void) {
    s32 (*update)(Particle151303EC *, Vec151303EC *) = func_151B8BE0;
    for (int i = -32; i <= 32; ++i) for (int j = -5; j <= 5; ++j)
    for (status = -1; status <= 1; ++status) {
        step = 0;
        actor.velocity.x = angle = i * 0.5f;
        actor.velocity.y = 8.0f;
        actor.velocity.z = j;
        actor.gravity = -3.0f;
        D_800BE9A4 = 0.125f;
        advanced = angle + j * 0.125f;
        output = 8.0f - 0.75f * angle;
        if (update(&actor, &previous) != status || step != 3) return 1;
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
        for old, new in [("velocity.z *", "velocity.y *"), ("gravity *", "gravity +"),
                         ("return func_151D9450", "return !func_151D9450")]:
            assert old in body and run(code.replace(old, new), "-O2") == 1
    print("native 2145 per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_151B8BE0", 116, 5)],
                    "build/src/game/generated_15D730.c.o": [("func_151303EC", 1712, 15)]})
    guest()
    native()
