#!/usr/bin/env python3
"""Verify the two-hit trace and the associated actor update on production and retail."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1F4650.c.o": [("func_151C71A0", 972, 9)],
    "build/src/game/generated_13D350.c.o": [("func_1511473C", 364, 11)],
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

    actor = 0x800CC2D0 + 2*0x32C
    base = actor & 0x1FFFFF
    helper = 0x15114348

    def update(cpu, pc, size, data):
        calls.append(tuple(cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)))
        if change:
            put(base+0x76, "H", 1234)

    put(helper, "II", 0x03E00008, 0)
    cpu.hook_add(UC_HOOK_CODE, update, None, helper, helper)
    put(0xDBEF4, "I", b)
    cases = itertools.product((-1, 0, 1), (-1, 0, 2), (0, 32767, 65535), (0., 0.5),
                              (-1.5, 0., 1.5), range(2), range(2), range(2), range(2))
    for index, count, value, scale, delta, flag, equal, change, present in cases:
        calls = []
        put(0xDBEF0, "i", count)
        put(0xA2F60, "f", scale)
        put(b+index*160+100, "f", delta)
        put(base+118, "3H", value, 0xCAFE, 0x5A5A)
        put(base+311, "B", flag)
        put(0xCBDA4, "H", index+(1 if equal else 2))
        run(0x1511473C, actor if present else 0, index)
        live = present and index < count
        expected = int((1234 if change else value)+scale*delta) & 65535 if live else value
        assert calls == [(index & 0xFFFFFFFF, actor+20, actor+24, actor+28)]*live
        assert get(base+118, "3H") == (expected, 0xCAFE, expected if live and flag and equal else 0x5A5A)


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
    subprocess.run([sys.executable, "-B", "-m", "unittest", "tools.tests.test_game_trace_pair_match"],
                   cwd=GAME.parent, check=True)
    print("334 words, 20 relocations, 2592 actor cases per image and 1280 linked traces")
