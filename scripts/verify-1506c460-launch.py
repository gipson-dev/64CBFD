"""Exercise the launch ABI with modeled actor allocation and effect helpers."""

from itertools import product
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import (
    UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3, UC_MIPS_REG_PC, UC_MIPS_REG_RA,
    UC_MIPS_REG_S0, UC_MIPS_REG_SP, UC_MIPS_REG_T0, UC_MIPS_REG_T4, UC_MIPS_REG_V0,
)

GAME = Path(__file__).resolve().parents[1] / "conker"
ENTRY = 0x1506C460
CALLS = [0x150641C0, 0x1506D2D0, 0x15073E14, 0x15073E8C, 0x15073F04, 0x150D7888]
ACTORS = 0x800CC2D0
STRIDE = 0x32C
SP = 0x801F0000
ORIGIN = 0x80120000
RETURN = 0x15001000
FREE, REUSE, RELEASE = 0x1505ED34, 0x1505EEB0, 0x15060F28


def verify(image):
    code = image[0x2D4B0:0x2275E0]
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert [0x15000000 + i for i in range(0, len(code), 4) if code[i:i+4] == jal] == CALLS
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def put(addr, fmt, *values):
        cpu.mem_write(addr & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def read(addr, fmt):
        raw = cpu.mem_read(addr & 0x1FFFFFFF, struct.calcsize(">" + fmt))
        return struct.unpack(">" + fmt, raw)

    def helper(uc, pc, size, data):
        calls.append(pc)
        result = 0
        if pc == FREE:
            result = ACTORS + free_slot * STRIDE
        elif pc == REUSE:
            assert uc.reg_read(UC_MIPS_REG_A0) == 4
            put(uc.reg_read(UC_MIPS_REG_A1), "I", 1)
            result = ACTORS + STRIDE
        elif pc == RELEASE:
            assert uc.reg_read(UC_MIPS_REG_A0) == ACTORS + STRIDE
            assert uc.reg_read(UC_MIPS_REG_A1) == 0
        elif pc == 0x10003C40:
            result = 0x80130000
        uc.reg_write(UC_MIPS_REG_V0, result)

    # Exercise the actual launcher and its two switches. Disable optional resource
    # records and targeting, and keep external allocation and effects isolated.
    for pc in (FREE, REUSE, RELEASE, 0x1515D440, 0x15083568, 0x10003C40,
               0x100226F0, 0x1506AC8C, 0x15158BD0, 0x1514EC1C, 0x10010154):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    put(0x82FA0, "i", -1)
    put(0xD154C, "I", ACTORS)
    put(ORIGIN, "fff", 3.5, -12, 40)
    count = 0
    policies = [([FREE], 0, 25), ([FREE], 4, 24), ([FREE, REUSE, RELEASE], 4, 25),
                ([REUSE, RELEASE], 5, 24)]
    for command, explicit, height, allocate, policy in product(
            range(20), (False, True), (0, 60), (0, 1), range(4)):
        expected, active, free_slot = policies[policy]
        calls = []
        cpu.mem_write(ACTORS & 0x1FFFFFFF, bytes(26 * STRIDE))
        put(0xC3E78, "B", 2)
        put(ACTORS + 25 * STRIDE, "I", 4)  # Slot 25 is outside the active count.
        put(ACTORS + 0x14, "fff", 10, 20, 30)
        for slot in range(1, active + 1):
            put(ACTORS + slot * STRIDE, "I", 4)
        put(SP + 16, "IIffIII", 0x123, command, height, 1.0, ORIGIN if explicit else 0, 1, allocate)
        cpu.reg_write(UC_MIPS_REG_A2, 0)
        cpu.reg_write(UC_MIPS_REG_A3, 0)
        cpu.reg_write(UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(UC_MIPS_REG_SP, SP)
        cpu.reg_write(UC_MIPS_REG_S0, 0x12345678)
        cpu.emu_start(ENTRY, RETURN, count=2000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == RETURN
        assert cpu.reg_read(UC_MIPS_REG_SP) == SP and cpu.reg_read(UC_MIPS_REG_S0) == 0x12345678
        selection = [p for p in calls if p in (FREE, REUSE, RELEASE)]
        assert selection == expected
        assert calls.count(0x10003C40) == calls.count(0x100226F0) == allocate
        actor = ACTORS + (free_slot if policy < 2 else 1) * STRIDE
        assert cpu.reg_read(UC_MIPS_REG_V0) == actor
        assert read(actor, "I") == (4,)
        assert read(actor + 0x83, "B") == (0x23,)
        assert read(actor + 0x124, "B") == (3,)
        assert read(actor + 0x284, "B") == (allocate,)
        assert read(actor + 0x31C, "I") == (0x80130000 if allocate else 0,)
        x, y, z = (3.5, -12, 40) if explicit else (10, 70, 30)
        assert read(actor + 0x14, "fff") == (x, 80 if height else y, z)
        count += 1
    # Execute the ride caller through its stores, stopping before the next helper.
    def stop_caller(uc, pc, size, data):
        uc.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, stop_caller, begin=0x150D78C0, end=0x150D78C0)
    for alternate in (0, 1):
        calls = []
        free_slot = 8
        actor = ACTORS + free_slot * STRIDE
        cpu.mem_write(ACTORS & 0x1FFFFFFF, bytes(26 * STRIDE))
        cpu.reg_write(UC_MIPS_REG_T0, alternate)
        cpu.reg_write(UC_MIPS_REG_T4, ACTORS)
        stop = 0x150D78C0 if alternate else 0x150D78FC
        cpu.emu_start(0x150D7830, 0x150D78FC, count=2000)
        assert cpu.reg_read(UC_MIPS_REG_PC) == stop and cpu.reg_read(UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(UC_MIPS_REG_V0) == actor
        assert read(actor + 0x83, "B") == (30 + 30 * alternate,)
        assert read(actor + 0x124, "B") == (3,)
        assert read(actor + 0x221, "b") == (-alternate,)
        assert read(actor + 0x284, "B") == (1 - alternate,)
        count += 1
    return count


if __name__ == "__main__":
    for path in (GAME / "conker.us.bin", GAME / "build/conker.us.bin"):
        print(path.relative_to(GAME), verify(path.read_bytes()), "launch cases passed")
