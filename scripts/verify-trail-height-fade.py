"""Compare the height-fade literal unit, linked callback and SDK32 sample rings."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY, POOL = 0x151CDB94, 0x800AAFE4
NAME = "func_151CDB94"
OBJ = "build/src/game/generated_1FA770.c.o"
SOURCE = "src/game/height_fade.c"


def images(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.replace(" && ", "\n").splitlines()
            if line.endswith(" " + SOURCE) and "/cc -c " in line]
    raw = tmp / "height.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    assert len(code) == 652 and len(refs) == 6
    mapped = {}
    for start, end, offset in [(156, 160, 0), (164, 168, 4), (180, 188, 8)]:
        for pos, kind in [(start, "R_MIPS_HI16"), (end, "R_MIPS_LO16")]:
            assert refs[pos] == [(kind, ".rodata")]
            mapped[pos] = [(kind, "D_800AAFE4")]
        assert struct.unpack_from(">H", code, end+2)[0] == offset
    assert payload(GAME / OBJ, NAME) == (code, mapped)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def check(address, offset, size):
        pos = elf_slot_offset(elf, address, size)
        data = elf[pos:pos+size]
        assert data == rom[offset:offset+size]
        return data

    assert check(0x8008A2A0, 0x22ED60, 4) == struct.pack(">I", ENTRY)
    pool = check(POOL, 0x24FAA4, 12)
    assert sections(raw)[".rodata"][1][:12] == pool
    return check(ENTRY, 0x1FB044, 652), pool


def cases():
    for start in range(8):
        for count in [-1, 0, 1, 2, 4, 7, 8]:
            for step in [0, 100, -100, 37]:
                for middle in [0, 1, 10, 19, 20, 50, 90, 91, 95, 99, 100, 101]:
                    heights = [middle+23] * 8
                    heights[start] = 23
                    if count > 1:
                        heights[(start+count-1) % 8] += step-middle
                    yield start, count, heights


def f32(value):
    return struct.unpack(">f", struct.pack(">f", value))[0]


def expected(start, count, heights):
    levels = [-3] * 8
    span = abs(heights[(start+count-1) % 8] - heights[start])
    if count <= 0 or not span:
        return levels
    for n in range(count):
        i = (start+n) % 8
        delta = heights[i]-heights[start]
        scale = f32(1/span)
        value = 255
        if delta < f32(span*f32(0.1970000118)):
            value = f32(f32(delta*f32(scale*f32(5.076141834)))*255)
        elif delta > f32(span-f32(span*f32(0.1))):
            value = f32(f32((span-delta)*f32(scale*10))*255)
        levels[i] = int(value) & 255 if -1 < value < 2**32 else 255
    return levels


def guest(code, pool):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(POOL & 0x1FFFFFFF, pool)
    cpu.reg_write(reg.UC_MIPS_REG_CP0_STATUS, cpu.reg_read(reg.UC_MIPS_REG_CP0_STATUS) | 0x20000000)
    actor, ring, stack, stop = 0x40000, 0x50000, 0x100000, 0x151FFF00
    rows = []
    for start, count, heights in cases():
        header = bytearray(160)
        header[0x25] = 8
        struct.pack_into(">bBB", header, 0x2C, count, start, (start+count) % 8)
        struct.pack_into(">I", header, 0x94, ring)
        data = bytearray([0xA5]*224)
        for i, h in enumerate(heights):
            struct.pack_into(">f", data, i*28+4, h)
            struct.pack_into(">h", data, i*28+20, -3)
        cpu.mem_write(actor, bytes(header))
        cpu.mem_write(ring, bytes(data))
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(ENTRY, stop, count=1500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 1 and cpu.mem_read(actor, 160) == header
        levels = expected(start, count, heights)
        for i, level in enumerate(levels):
            struct.pack_into(">h", data, i*28+20, level)
        assert cpu.mem_read(ring, 224) == data, (start, count, heights, levels)
        rows.append([start, count, *heights, *levels])
    print(len(rows), "guest rings passed")
    return rows


def native(tmp, rows):
    source = (GAME / SOURCE).read_text()
    values = ",\n".join("{" + ",".join(map(str, row)) + "}" for row in rows)
    driver = """
f32 fabsf(f32 x) { return __builtin_fabsf(x); }
static const int cases[][18] = {
""" + values + """
};
static struct { u8 header[0x94]; HeightSample151CDB94 *samples; } actor;
static HeightSample151CDB94 ring[8];
static int run(void) {
    actor.samples = ring;
    actor.header[0x25] = 8;
    for (unsigned n = 0; n < sizeof(cases)/sizeof(cases[0]); n++) {
        const int *row = cases[n];
        actor.header[0x2C] = row[1];
        actor.header[0x2D] = row[0];
        actor.header[0x2E] = (row[0] + row[1] + 8) % 8;
        for (int i = 0; i < 8; i++) {
            ring[i].height = row[2+i];
            ring[i].level = -3;
        }
        if (func_151CDB94((u8 *)&actor) != 1) return 1;
        for (int i = 0; i < 8; i++) if (ring[i].level != row[10+i]) return 1;
    }
    return 0;
}
""" + START
    path, exe = tmp / "fade.c", tmp / "fade"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("5.076141834f", "4.0f"), ("10.0f", "8.0f"), ("0.1970000118f", "0.15f")]:
            assert old in source
            path.write_text(source.replace(old, new) + driver)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(old != new), (old, opt)
    print(len(rows), "native cases and three negative controls per profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder), guest(*images(Path(folder))))
