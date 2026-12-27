"""Check the actor distance scale, including the linked distance calculation."""
import csv
from itertools import product
from math import sqrt
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, DISTANCE, STOP = 0x15074A94, 0x1505A72C, 0x151FFF00
POOL = (0.2, 0.3, 1500., 0.3, 1300., 0.02)
ACTORS = 0xCC2D0


def compiler(tmp):
    obj = "build/src/game_981E0.c.o"
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(r["function"] != "func_15074A94" for r in csv.DictReader(stream))
    raw = compile_literal_slot(tmp, obj, "actor_distance_scale", "D_8009A0E8", POOL, ENTRY, 232)
    assert len(raw[1]) == 19 and raw == payload(GAME / obj, "func_15074A94")


def f(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def cases():
    positions = [(v, 0., 0.) for v in (0., 199., 200.-2**-16, 200., 200.+2**-16,
                 850., 1500.-2**-13, 1500., 1500.+2**-13, 2200.)]
    positions.extend([(0., -500., 0.), (0., 0., 300.), (-111., 234., 507.)])
    for xyz, saved, current in product(positions, (-1., 0., f(.2)-2**-26, f(.2), 0.5, 2.), (.125, 1., 3.)):
        x, y, z = xyz
        dist = f(sqrt(f(f(f(x*x) + f(z*z)) + f(y*y))))
        base = current if saved < f(.2) else saved
        result = base
        if dist < 200:
            result = f(.3)
        elif dist <= 1500:
            factor = f(f(dist - 200.) / 1300.)
            result = f(f(f(base - f(.3)) * factor) + f(.3))
        yield xyz, dist, saved, current, base, result


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    for addr, size in [(ENTRY, 232), (DISTANCE, 68)]:
        off = elf_slot_offset(elf, addr, size)
        pos = addr - 0x15000000 + 0x2D4B0
        code = elf[off:off+size]
        assert code == rom[pos:pos+size]
        cpu.mem_write(addr, code)
    assert rom[0x22AF78:0x22AF7C] == struct.pack(">I", ENTRY)
    pos = 0x2275E0 + 0x9A0E8 - 0x82B20
    pool = rom[pos:pos+24]
    assert pool == struct.pack(">6f", *POOL)
    cpu.mem_write(0x9A0E8, pool)
    count = 0
    for xyz, dist, saved, current, base, result in cases():
        active = ACTORS if not dist else ACTORS + 0x32C
        cpu.mem_write(0xD154C, struct.pack(">I", 0x80000000 + active))
        cpu.mem_write(ACTORS, bytes(2*0x32C))
        cpu.mem_write(active+0x14, struct.pack(">3f", *xyz))
        cpu.mem_write(active+0x148, struct.pack(">f", saved))
        cpu.mem_write(active+0x154, struct.pack(">f", current))
        expected = cpu.mem_read(ACTORS, 2*0x32C)
        offset = active - ACTORS
        struct.pack_into(">f", expected, offset+0x148, base)
        struct.pack_into(">3f", expected, offset+0x154, result, result, .02)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x801F0000)
        cpu.emu_start(ENTRY, STOP, count=90)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x801F0000
        assert cpu.mem_read(ACTORS, len(expected)) == expected, (xyz, saved, current)
        count += 1
    print(count, "linked MIPS cases")


def native(tmp):
    body = (GAME / "src/game/actor_distance_scale.c").read_text()
    rows = ["{" + ",".join(v.hex()+"f" for v in row[1:]) + "}" for row in cases()]
    code = body + r"""
struct127 D_800CC2D0[26];
struct127 *D_800D154C;
static f32 distanceInput;
static int calls;
f32 func_1505A72C(struct127 *first, struct127 *second) {
    calls += first == D_800CC2D0 && second == D_800D154C ? 1 : 100;
    return distanceInput;
}
static const f32 rows[][5] = {
""" + ",\n".join(rows) + r"""
};
static int run(void) {
    struct127 *actor = D_800D154C = &D_800CC2D0[1];
    for (unsigned i = 0; i < sizeof(rows)/sizeof(rows[0]); i++) {
        calls = 0;
        distanceInput = rows[i][0];
        actor->unk148 = rows[i][1];
        actor->unk154 = rows[i][2];
        actor->unk158 = actor->unk15C = -1.f;
        func_15074A94();
        if (calls != 1 || actor->unk148 != rows[i][3] || actor->unk154 != rows[i][4] ||
            actor->unk158 != rows[i][4] || actor->unk15C != 0.02f) return 1;
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    path, exe = tmp/"test.c", tmp/"test"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [("< 0.2f", "<= 0.2f"), ("1300.0f", "1299.0f"), ("0.02f", "0.2f")]:
        assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print(len(rows), "native cases per profile, three negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        compiler(Path(folder))
        guest()
        native(Path(folder))
