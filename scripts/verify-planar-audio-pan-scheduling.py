"""Verify the Init pan encoder through its Game caller and signed lookup."""
import math
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from unicorn import UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_1000B060"
UNIT = "src/init_A420.c"
ENTRY = 0x1000B060
CALLER = 0x151C2050
LOOKUP = 0x150487E0


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "pan.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 332 and code == fitted and refs == bindings and len(refs) == 5
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert not any(row["function"] == NAME for row in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: sym[1] for _, name, sym, _ in symbol_rows(elf)}
    linked = struct.pack(">83I", *bound_blob(code, refs, symbols, elf_order=True))
    blocks = {}
    for pc, start, size in [(ENTRY, 0xB060, 336), (CALLER, CALLER-0x14FD2B50, 0x24C),
                            (LOOKUP, LOOKUP-0x14FD2B50, 132), (0x8002C214, 0x2C214, 12),
                            (0x80098E00, 0x23D8C0, 520)]:
        pos = elf_slot_offset(elf, pc, size)
        blocks[pc] = rom[start:start+size]
        assert elf[pos:pos+size] == blocks[pc], hex(pc)
    assert linked + bytes(4) == blocks[ENTRY]
    return blocks


def single(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def cases(blocks):
    limit, scale = struct.unpack(">fd", blocks[0x8002C214])
    *table, factor, quarter = struct.unpack(">256Hff", blocks[0x80098E00])
    for x, z in [(0, 0), (limit-2**-30, 0), (limit, 0), (limit+2**-30, 0),
                 (1, 0), (-1, 0), (0, 1), (0, -1), (3, 4), (-3, 4),
                 (3, -4), (-3, -4), (1, 1), (-1, -1), (0.001, -0.002)]:
        x, z = single(x), single(z)
        radius = single(math.sqrt(single(single(x*x) + single(z*z))))
        value = single(x/radius) if radius > limit else radius
        index = int(single(abs(value)*factor))
        angle = int(single(table[index]*quarter)/65536 * scale)
        if value < 0:
            angle = -angle
        if z > 0:
            angle = (-128 if angle < 0 else 128) - angle
        yield x, z, angle


def pan(turn):
    a = (turn + 128) % 256 - 128
    if -32 <= a < 32:
        return 64 + 2*a
    if 32 <= a < 96:
        return 128 | (159-a)
    if -96 <= a < -32:
        return 128 | (-31-a)
    return 192


def guest(blocks):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x20000)
    cpu.mem_map(0x15000000, 0x200000)
    for pc, data in blocks.items():
        cpu.mem_write(pc & 0x1FFFFFFF, data)
    sp, vector = 0x70000, 0x60000
    count = 0
    for x, z, heading in cases(blocks):
        cpu.mem_write(vector, struct.pack(">fff", x, 123, z))
        for camera in range(256):
            cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
            cpu.reg_write(reg.UC_MIPS_REG_T3, vector)
            cpu.reg_write(reg.UC_MIPS_REG_A2, 1)
            cpu.reg_write(reg.UC_MIPS_REG_F6, struct.unpack(">I", struct.pack(">f", camera))[0])
            cpu.mem_write(sp+64, bytes([255])*4)
            cpu.emu_start(0x151C21C0, 0x151C2254, count=200)
            result, = struct.unpack(">I", cpu.mem_read(sp+64, 4))
            assert result == pan(heading+camera), (x, z, heading, camera, result)
            count += 1
    print(count, "caller and lookup cases passed")


DRIVER = r"""
#include <ultra64.h>
static const f32 D_8002C214 = @limit, D_80099000 = @factor, D_80099004 = @quarter;
static const f64 D_8002C218 = @scale;
static const u16 D_80098E00[] = {@table};
#define fabsf __builtin_fabsf
f32 sqrtf(f32 v) {
    __asm__("sqrtss %1, %0" : "=x"(v) : "x"(v));
    return v;
}
@lookup
@body
static s32 (*volatile encode)(f32, f32, s32) = func_1000B060;
static const struct { f32 x, z; s32 heading; } vectors[] = {@vectors};
static const u8 expected[] = {@expected};
static int run(void) {
    u32 i, j;
    for (i = 0; i < sizeof(vectors)/sizeof(vectors[0]); i++) {
        for (j = 0; j < 65538; j++) {
            s32 camera = j == 65536 ? (-2147483647-1) : j == 65537 ? 2147483647 : (s16)j;
            if (encode(vectors[i].x, vectors[i].z, camera) !=
                expected[((u32)camera + vectors[i].heading) & 255]) return 1;
        }
    }
    return 0;
}
"""


def native(tmp, blocks):
    def function(unit, prefix):
        source = (GAME / unit).read_text()
        start = source.index(prefix)
        return source[start:source.index("\n}", start)+2]

    limit, scale = struct.unpack(">fd", blocks[0x8002C214])
    *table, factor, quarter = struct.unpack(">256Hff", blocks[0x80098E00])
    vectors = list(cases(blocks))
    driver = DRIVER
    for name, value in {
        "limit": limit.hex()+"f", "factor": factor.hex()+"f", "quarter": quarter.hex()+"f",
        "scale": scale.hex(), "table": ",".join(map(str, table)),
        "lookup": function("src/game_75C90.c", "f32 func_150487E0(f32 arg0) {"),
        "vectors": ",".join("{%sf,%sf,%d}" % (x.hex(), z.hex(), h) for x, z, h in vectors),
        "expected": ",".join(str(pan(i)) for i in range(256)),
    }.items():
        driver = driver.replace("@"+name, value)
    body = function(UNIT, "s32 func_1000B060(f32 x, f32 z, s32 cameraAngle) {")
    path, exe = tmp / "pan.c", tmp / "pan"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, status in [(body, 0), (body.replace("D_8002C214 <", "D_8002C214 <="), 1),
                                (body.replace("rearFlag = 0x80", "rearFlag = 0"), 1)]:
            path.write_text(driver.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=30).returncode == status
        print(opt, len(vectors)*65538, "native cases and two controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        blocks = images(tmp)
        guest(blocks)
        native(tmp, blocks)
