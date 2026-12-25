#!/usr/bin/env python3
"""Check camera collision, actor effect bursts and ring decay on both images."""
from pathlib import Path
import runpy
import itertools
import os
import tempfile
from unittest.mock import patch
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
os.environ["CBFD_ACTOR_BURSTS_INSTALLED"] = "1"
from tools.tests import game_actor_effect_bursts_150be494_match_guest as bursts
from tools.tests import game_ring_parameter_decay_1515c534_reference as ring
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_157840.c.o": [("func_1512BB10", 1368, 35)],
    "build/src/game/generated_EB340.c.o": [("func_150BE494", 952, 43)],
    "build/src/game_1897A0.c.o": [("func_1515C534", 448, 4)],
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

    events = []

    def helper(machine, pc, size, unused):
        events.append(pc)
        if pc == 0x15044380:
            probe = machine.reg_read(reg.UC_MIPS_REG_A3) & 0x1FFFFFFF
            assert get(probe, "I") == (0x2D,) and get(probe + 0x318, "I") == (a,)
            assert get(0xCBDD2, "BBB") == (1, 0, 1)
            put(probe + 0x14, "fff", 11, 22, 33)
            machine.reg_write(reg.UC_MIPS_REG_V0, hit)
        elif pc == 0x1510E8BC:
            put(machine.reg_read(reg.UC_MIPS_REG_A2) & 0x1FFFFFFF, "f", floor)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (0x15044380, 0x1510E8BC, 0x151236D0):
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    for flags, state, hit, floor, mode in itertools.product(
            (0, 0x80010000, 0x80, 0x200, 0x40000), (0, 64, 256), (0, 1), (-80, 30), (0, 27)):
        events.clear()
        cpu.mem_write(a, bytes(0x9A0))
        put(a + 0x3D0, "II", b, c)
        put(a + 0x84, "I", flags)
        put(a + 0x2C, "I", state)
        put(a + 0x23C, "B", 1)
        put(0xBE9F0, "I", mode)
        put(0x89121, "BB", 6, 7)
        put(0xCBDD2, "BBB", 0, 8, 9)
        run(0x1512BB10, a)
        skip = bool(flags & 0x40280 or state == 64)
        query = hit and not skip and mode != 27 and state != 256
        assert events == ([] if skip else [0x15044380]) + ([0x1510E8BC] if query else []) + [0x151236D0]
        assert get(0x89121, "BB") == (6, 7) and get(0xCBDD2, "BBB") == (0, 8, 9)
        assert get(a + 0x3E8, "B") == (int(skip or not hit),)
        if not skip:
            y = 0 if state == 256 else max(22, floor + 40) if query else 22
            assert get(a + 0x2F8, "fff") == (11, y, 33)

    program = struct.unpack_from(">238I", text, bursts.ENTRY - 0x15000000)
    assert struct.unpack_from(">4I", text, bursts.CALL - 0x15000000) == bursts.window
    for count, case in enumerate(bursts.cases(), 1):
        bursts.run(program, case)
    print("120 camera cases,", count, "actor burst cases")
    assert struct.unpack_from(">I", data, 0x22ED1C - 0x2275E0)[0] == ring.ENTRY
    program = struct.unpack_from(">112I", text, ring.ENTRY - 0x15000000)
    with tempfile.TemporaryDirectory() as tmp, patch.object(ring, "O", Path(tmp)), \
            patch.object(ring.fp32, "O", Path(tmp)):
        for pc, length in ((ring.APPEND, 160), (ring.REMOVE, 88)):
            start = pc - 0x15000000
            (Path(tmp) / f"func_{pc:08X}-original.bin").write_bytes(text[start:start+length])
        for count, case in enumerate(ring.cases(), 1):
            ring.check(program, case)
        print(count, "ring cases")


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
    print("692 words, 82 relocations")
