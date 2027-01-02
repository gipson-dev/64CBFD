"""Check the actor surface effect and optional decal against the US image."""
import csv
import unittest
from tools.tests.test_game_surface_effect import SurfaceEffectTests
from tools.tests.test_game_projected_packet_draw import native_command
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_129EE0.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_150FCFD4"


def verify(objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 1344 and raw == fitted
    assert len(refs) == 27 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150FCFD4
    pos = elf_slot_offset(elf, symbols[NAME], 1344)
    words = bound_blob(raw, refs, symbols)
    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    assert struct.pack(">336I", *words) == elf[pos:pos+1344] == rom[offset:offset+1344]

    result = unittest.TextTestRunner().run(unittest.defaultTestLoader.loadTestsFromTestCase(SurfaceEffectTests))
    assert result.testsRun == 2 and result.wasSuccessful() and not result.skipped
    replay(elf, elf[pos:pos+1344])
    native(objects, (GAME / UNIT).read_text())


def replay(elf, code):
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn import mips_const as reg

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    entry, stop = 0x150FCFD4, 0x151FF000
    actor, effect, stack = 0x110000, 0x120000, 0x180000
    for base in (0, 0x10000000, 0x15000000):
        cpu.mem_map(base, 0x200000)
    cpu.mem_write(entry, code)
    for address, length in ((0x800A1F30, 16), (0x800A5480, 12)):
        pos = elf_slot_offset(elf, address, length)
        cpu.mem_write(address & 0x1FFFFFFF, elf[pos:pos+length])

    def read(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def hook(uc, addr, size, data):
        calls.append(addr)
        sp = uc.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == stack - 456
        a, b, c, d = [uc.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        result = 0
        if addr == 0x1504715C:
            uc.mem_write(a, bytes(36))
        elif addr == 0x15046C80:
            uc.mem_write(d, struct.pack(">fh", 24, 17))
            result = hit
        elif addr == 0x1513D2F0:
            assert d == 43 and read(a + 28, "fff") == (11, y, -8)
            result = effect if allocated else 0
        elif addr == 0x10022EC0:
            assert a == effect + 0x110 and c == 92
            uc.mem_write(a, bytes(uc.mem_read(b, c)))
            result = a
        elif addr == 0x1516284C:
            assert read(b, "iii") == (11, y, -8)
            result = 0x130000
        elif addr == 0x1513D594:
            assert a == sp + 96 and read(a, "BBHH") == (3, 0, 0x3103, 300)
            assert read(a + 28, "fff") == (11, 29, -8)
            assert read(sp + 28, "ff") == (50, 50)
            assert read(read(sp + 40, "I")[0], "h") == (17,)
            assert read(sp + 60, "II") == (slot, context)
            result = 0x140000
        uc.reg_write(reg.UC_MIPS_REG_V0, result)

    helpers = [0x1504715C, 0x15046C80, 0x1505D024, 0x150ADA68, 0x1000FA64,
               0x1513D2F0, 0x10022EC0, 0x1516284C, 0x1513D594]
    for address in helpers:
        delay = 0x44800000 if address == 0x150ADA68 else 0
        cpu.mem_write(address, struct.pack(">II", 0x03E00008, delay))
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    for case in range(32):
        active, hit, allocated = case & 1, (case >> 1) & 1, (case >> 2) & 1
        slot, context = (255 if case & 8 else 7), (1 if case & 16 else 19)
        y = 24 if hit else 6
        calls = []
        cpu.mem_write(actor + 7, bytes([254 + active]))
        cpu.mem_write(actor + 20, struct.pack(">fff", 11, 6, -8))
        cpu.mem_write(stack - 456, bytes([case]) * 456)
        for i, arg in enumerate((actor, slot, context)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, arg)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(entry, stop, count=1000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        expected = helpers[:3] + [helpers[3]] * 3 + helpers[4:6]
        if allocated:
            expected += helpers[6:8+hit]
        assert calls == (expected if active else [])
        if active and allocated:
            assert read(effect + 0x134, "II") == (0x130000, 0x140000 if hit else 0)


def native(tmp, source):
    start = source.index("void " + NAME + "(struct127 *actor,")
    body = source[start:source.index("\n}", start) + 2]
    types = source[source.rindex("typedef struct", 0, source.index("} SurfaceQuery;")):
                   source.index("extern f32 D_800A1F30")]
    fixture = Path(__file__).with_suffix(".c").read_text().replace("/* TYPES */", types)
    for opt in ("-O0", "-O2", "-O3"):
        cases = [(body, 0)]
        if opt == "-O2":
            for old, new in (("decal.life = 300", "decal.life = 301"),
                             ("origin.y + 5.0f", "origin.y + 4.0f"),
                             ("50.0f, 50.0f, 0, query.vertices", "49.0f, 50.0f, 0, query.vertices")):
                assert body.count(old) == 1
                cases.append((body.replace(old, new), 42))
        for code, expected in cases:
            path = tmp / "surface.c"
            exe = tmp / "surface"
            path.write_text(fixture.replace("/* BODY */", code))
            subprocess.run([*native_command(opt), path, "-o", exe], cwd=ROOT, check=True)
            assert subprocess.run([exe], timeout=5).returncode == expected
    print("336 direct words, 27 bindings, 32 guest cases, 3 native profiles and 3 negative controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
