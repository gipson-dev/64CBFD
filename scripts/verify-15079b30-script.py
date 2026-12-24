#!/usr/bin/env python3
"""Exercise actor script command 0xC0 and its reused stack destination in MIPS."""
import itertools
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

GAME = Path(__file__).resolve().parents[1] / "conker"
ENTRY, LOOP, NEXT = 0x15079B30, 0x1507BCD0, 0x1507BD74
SP, SCRIPT, SCRATCH = 0x801E0000, 0x80110000, 0x80120000
TABLE, FIELDS, OPS = 0x80086A30, 0x8009A19C, 0x8009A1C8
PLAYERS, STRIDE = 0x800CC2D0, 812
ACTOR, OTHER = PLAYERS + STRIDE, PLAYERS + 2 * STRIDE
CURRENT, INDEX = 0x800D154C, 0x800C3E78
RESOLVE, LOOKUP, HEADING = 0x15083FB0, 0x1507BB28, 0x15079A98
COUNTERS = (0x2E4, 0x2E8, 0x2EC)


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def execute(image):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def read(p, size):
        return bytes(cpu.mem_read(p & 0x1FFFFFFF, size))

    def write(p, data):
        cpu.mem_write(p & 0x1FFFFFFF, data)

    def word(p):
        return int.from_bytes(read(p, 4), "big")

    assert word(TABLE) == ENTRY
    seen = set()
    calls = []
    results = []

    def trace(uc, pc, size, user):
        if pc == NEXT:
            if word(ACTOR + 0x218) == SCRIPT + length:
                uc.emu_stop()
            return
        if pc == ENTRY:
            assert uc.reg_read(reg.UC_MIPS_REG_RA) == 0x1507BD68
            assert uc.reg_read(reg.UC_MIPS_REG_SP) == SP
            return
        if ENTRY < pc < ENTRY + 1012:
            seen.add(pc)
            return
        arg = uc.reg_read(reg.UC_MIPS_REG_A0)
        calls.append(pc)
        if pc == RESOLVE:
            assert arg == selector - 2
            value = 2 if selector == 2 else 0xFFFFFFFF
        elif pc == LOOKUP:
            assert arg == 0 and uc.reg_read(reg.UC_MIPS_REG_A1) == 0xFE
            assert word(CURRENT) == OTHER and read(INDEX, 1) == bytes([2])
            value = SCRIPT + 32
        else:
            assert pc == HEADING and arg == (3 if calls.count(HEADING) == 1 else 1)
            value = 10 if arg == 3 else heading
        uc.reg_write(reg.UC_MIPS_REG_V0, value)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    targets = {word(FIELDS + 4*i) for i in range(11)} | {word(OPS + 4*i) for i in range(7)}
    for address in (*targets, ENTRY, NEXT, RESOLVE, LOOKUP, HEADING):
        cpu.hook_add(UC_HOOK_CODE, trace, begin=address, end=address)

    def run(commands, seed=SCRATCH):
        nonlocal length
        calls.clear()
        length = len(commands)
        write(SCRIPT, commands)
        write(SP-8, pack("I", seed))
        write(SCRATCH, pack("I", 40))
        write(SCRATCH+4, pack("I", 90))
        write(ACTOR, bytes(2*STRIDE))
        write(ACTOR+0x218, pack("I", SCRIPT))
        write(ACTOR+0x222, bytes([3]))
        write(ACTOR+0x23D, bytes([7]))
        write(OTHER+0xB8, pack("f", 1.))
        write(OTHER+0x21C, pack("H", 123))
        write(CURRENT, pack("I", ACTOR))
        write(INDEX, bytes([1]))
        write(0x800BE9E4, pack("I", 5))
        write(0x800CC264, pack("h", -9))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.emu_start(LOOP, 0x15000000, count=900)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == NEXT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR
        assert word(CURRENT) == ACTOR and read(INDEX, 1) == bytes([1])
        assert word(ACTOR+0x218) == SCRIPT + length
        results.append((tuple(calls), read(ACTOR, STRIDE*2), read(SCRATCH, 8), word(SP-8)))

    def command(field, op, source=0, value=0xFE):
        return bytes([0xC0, value, source, field, op])

    length = 0
    changes = (254, -1, 5, 1, -5, 9, -9, 0)
    for selector, field, op in itertools.product((0, 1, 2, 255), (1, 2, 3), range(8)):
        run(command(field, op, selector))
        assert calls == ([RESOLVE] if selector >= 2 else [])
        for player in (ACTOR, OTHER):
            for i, off in enumerate(COUNTERS, 1):
                selected = selector != 255 and player == (OTHER if selector == 2 else ACTOR)
                expected = changes[op] if selected and field == i else 0
                assert word(player+off) == expected & 0xFFFFFFFF

    selector = 2
    for heading, field in itertools.product((9, 10, 11), range(4, 12)):
        run(command(field, 3, selector))
        if field in (4, 5):
            assert calls == [RESOLVE, LOOKUP]
            assert read(OTHER+0x232, 1) == bytes([254])
            assert word(OTHER+0x218) == SCRIPT+32 and read(OTHER+0x21C, 2) == bytes(2)
        elif field == 6:
            assert read(OTHER+0xC8, 4) == pack("f", 254.)
        elif field == 7:
            assert word(OTHER+0xB8) == 0
        elif field == 8:
            assert calls == [RESOLVE, HEADING, HEADING]
            assert read(ACTOR+0x221, 1) == bytes([254 if heading < 10 else 0])
        elif field == 9:
            assert read(ACTOR+0x244, 2) == pack("H", 0x3FE)
        elif field == 10:
            assert read(ACTOR+0x236, 1) == bytes([5])
        else:
            assert read(ACTOR+0x22A, 1) == bytes([254])

    # Synthetic out-of-range fields demonstrate the dependence on the previous frame.
    for field, op in itertools.product((0, 12, 255), range(8)):
        for seed in (SCRATCH, SCRATCH+4):
            run(command(field, op), seed)
            for p, initial in ((SCRATCH, 40), (SCRATCH+4, 90)):
                expected = initial if p != seed else (254 if op == 0 else initial + changes[op])
                assert word(p) == expected
        for prior, off in enumerate(COUNTERS, 1):
            run(command(prior, 0, value=40) + command(field, op))
            assert word(SP-8) == ACTOR+off and word(SCRATCH) == 40
            assert word(ACTOR+off) == (254 if op == 0 else 40 + changes[op])
    assert seen == targets and len(seen) == 17
    return results


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    retail = execute((GAME / "conker.us.bin").read_bytes())
    assert len(retail) == 240
    assert execute((GAME / "build/conker.us.bin").read_bytes()) == retail
    print("240 cases per image, 17 distinct switch destinations, stack reuse reproduced")
