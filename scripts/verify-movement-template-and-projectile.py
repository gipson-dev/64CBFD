#!/usr/bin/env python3
"""Check movement, template construction and projectile traces against retail."""
from pathlib import Path
import runpy
import subprocess
import tempfile
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

from tools.tests import game_template_instance_150121c0_reference as template

TARGETS = {
    "build/src/game_77AD0.c.o": [("func_1504C0E8", 1900, 46)],
    "build/src/game_3F670.c.o": [("func_150121C0", 420, 9)],
    "build/src/game/generated_1EF500.c.o": [("func_151C43E0", 304, 2)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b, c = 0x100000, 0x110000, 0x120000
    stack, stop = 0x80180000, 0x15001000

    def put(addr, fmt, *args):
        cpu.mem_write(addr, struct.pack(">" + fmt, *args))

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def run(pc, *args):
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.emu_start(pc, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    def bits(x):
        return struct.unpack(">I", struct.pack(">f", x))[0]

    def capture(cpu, pc, size, user):
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = cpu.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
        if pc == 0x15081690:
            args.extend(get(sp+16, "11I"))
            trace = args[7]
            assert args == [c, *map(bits, (1, 2, 3, 4, 5, 6)), trace, bits(distance),
                            1, 0, int(not flags & 8), 0xFFFFFFFB, 0, 75]
            assert trace == stack-224+0x64
            put(trace & 0x1FFFFF, "I", c+8)
            put((trace & 0x1FFFFF)+0x59, "B", hit)
            put(b+0x90, "I", c+4)
        else:
            args.extend(get(sp+16, "2I"))
            trace = stack-224+0x64
            assert args == [c+8, c, a, trace+8, trace+32, trace]
        calls.append(pc)

    query, impact = 0x15081690, 0x151C2EF0
    for pc in (query, impact):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, capture, None, pc, pc)

    put(a+0x34, "3f", 1, 2, 3)
    put(b+0x60, "3f", 4, 5, 6)
    put(b+0xA8, "b", -5)
    put(b+0xAC, "i", 75)
    for flags in range(16):
        for hit in (0, 1, 2, 255):
            for speed in (0, 1, -2, 0.5):
                for remaining in (0, 1, 2, 3):
                    calls = []
                    put(b, "B", flags)
                    put(b+0x8C, "fI4xf", remaining, c, speed)
                    distance = speed * min(2, remaining)
                    active = bool(flags & 4 and distance)
                    blocked = active and hit >= 2
                    assert run(0x151C43E0, a, b, bits(2)) == int(not blocked)
                    assert calls == [query]*active + [impact]*blocked, (calls,flags,hit,speed,remaining)

    with tempfile.TemporaryDirectory() as tmp:
        template.O = Path(tmp)
        for name, code in (("func_1510F800", text[0x10F800:0x10F820]),
                           ("func_15132A4C", text[0x132A4C:0x132A88]),
                           ("memcpy", init[0x21EC0:0x21EEC])):
            (template.O / (name+"-original.bin")).write_bytes(code)
        assert text[0x12364:0x12370] == bytes(12)
        words = struct.unpack_from(">105I", text, 0x121C0)
        cases = list(template.cases())
        assert len(cases) == 720
        for case in cases:
            template.check(words, case)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    subprocess.run([sys.executable, "-B", "-m", "unittest", "tools.tests.test_game_motion_1504c0e8"],
                   cwd=GAME.parent, check=True)
    print("656 words, 57 relocations, 1024 traces, 720 constructors, 768 movement cases")
