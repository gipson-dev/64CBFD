#!/usr/bin/env python3
"""Check the random effect descriptor and midpoint motion on both images."""
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_176A00.c.o": [("func_1514AD9C", 472, 36), ("func_1514BF9C", 700, 6)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b = 0x100000, 0x110000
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

    from tools.tests.test_game_midpoint_motion import cases, actor_image

    for ticks, dt, inv, values, final in cases():
        cpu.mem_write(a, bytes(actor_image(values)))
        put(0xBE9E4, "I", ticks)
        put(0xBE9A4, "ff", dt, inv)
        run(0x1514BF9C, a)
        assert cpu.mem_read(a, 0x180) == actor_image(final + values[6:])

    # Supply exact binary fractions to isolate draw order and packet arithmetic.
    put(0xA57CC, "15f", *range(1, 16))
    put(0x150ADA68, "III", 0x44820000, 0x03E00008, 0)  # mtc1 v0,f0
    for addr in (0x150ADA20, 0x15149550):
        put(addr, "II", 0x03E00008, 0)

    def helper(machine, address, size, unused):
        assert address == calls.pop(0)
        if address == 0x150ADA68:
            result = struct.unpack(">I", struct.pack(">f", samples.pop(0)))[0]
        elif address == 0x150ADA20:
            result = draws.pop(0)
        else:
            packet = machine.reg_read(reg.UC_MIPS_REG_A0) & 0x1FFFFFFF
            assert [machine.reg_read(reg.UC_MIPS_REG_A1+i) for i in range(3)] == [10, 0, 0]
            assert get((machine.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFFFF)+16, "II") == (i, group)
            assert get(packet, "8f") == (i, -i, 1, 165, 1210, 192.5, 1320, 1430)
            assert get(packet+32, "3H4BH4BIB") == (
                0x6231, 0x1A4D, seed % 17 + 16, 0, 0, 0, 255, 1,
                group % 156 + 100, 255, 0, 1, 0, 28)
            assert get(packet+56, "4f") == (907.5, 0, 1, 2)
            result = b if i % 2 else 0
        machine.reg_write(reg.UC_MIPS_REG_V0, result)

    for addr in (0x150ADA68, 0x150ADA20, 0x15149550):
        cpu.hook_add(UC_HOOK_CODE, helper, begin=addr, end=addr)
    for i in range(256):
        put(a, "3f", i, -i, 1)
        seed = i * 0x01010101
        group = 0xFFFFFFFF - seed
        draws, samples = [seed, group], [0.5, 0.25, 0.75]
        calls = [0x150ADA68, 0x150ADA68, 0x150ADA20, 0x150ADA68, 0x150ADA20, 0x15149550]
        assert run(0x1514AD9C, a, i, group) == (b if i % 2 else 0)
        assert not calls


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
    print("293 words, 42 relocations, 496 calls per image")
