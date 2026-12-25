#!/usr/bin/env python3
"""Check the view-facing projectile trail against both Game images."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1EF500.c.o": [("func_151C2AD0", 892, 4)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    actor, dest, cameras = 0x80110000, 0x80110A00, 0x80140000
    stack, heap = 0x801F0000, 0x10003C40
    calls = []

    def put(addr, fmt, *args):
        cpu.mem_write(addr & 0x1FFFFF, struct.pack(">" + fmt, *args))

    def allocate(uc, pc, size, _):
        calls.append(tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)))
        uc.reg_write(reg.UC_MIPS_REG_V0, dest if half >= 0 else 0)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, allocate, begin=heap, end=heap)
    # Axis-aligned cross products, a stationary actor and an end-on view.
    cases = [
        ((6, 0, 0), (0, 6, 0), (0, 0, -1)),
        ((0, -8, 0), (0, 0, 7), (1, 0, 0)),
        ((0, 0, 2), (3, 0, 0), (0, -1, 0)),
        ((0, 0, 0), (4, 4, 4), (0, 0, 0)),
        ((6, 0, 0), (7, 0, 0), (0, 0, 0)),
    ]
    start = (10, -8, 23)
    count = 0
    for view, fresh, half, case, width, alpha in itertools.product(
            range(4), range(2), (-1, 0, 1), cases, (0, 2.75, -4), (0, 211)):
        if half < 0 and not fresh:
            continue
        motion, ray, side = case
        calls.clear()
        put(actor, "512x")
        put(actor+0x73, "B", 20)
        put(actor+0x5C, "B", alpha)
        put(actor+0x100+view*4, "I", 0 if fresh else dest)
        put(0xBE9C0, "B", int(half == 0))
        put(0xDBFF0, "I", cameras)
        put(cameras+view*2464+760, "3f", *(a-b*0.5-c for a, b, c in zip(start, motion, ray)))
        put(dest-4, "136s", b"Z"*136)
        put(actor+192, "64s", bytes(range(64)))
        put(actor+44, "f", width)
        put(actor+52, "3f", *start)
        put(actor+288, "3f", *motion)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_S0, actor)
        cpu.reg_write(reg.UC_MIPS_REG_A2, view)
        # Use the actual slot-20 dispatch, buffer selection, memcpy and camera lookup.
        cpu.emu_start(0x1513DC04, 0x1513DC2C, count=3000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x1513DC2C
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert calls == ([(128, 1, 2, 1)] if fresh else [])
        result = dest+half*64 if half >= 0 else 0
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result
        buf = bytearray(bytes(range(64))*2 if fresh and result else b"Z"*128)
        if result:
            for j in range(4):
                k = half*64+16*j
                coords = [int(a-(b if j in (1, 2) else 0)+c*width*(-1 if j<2 else 1))
                          for a, b, c in zip(start, motion, side)]
                struct.pack_into(">3hH", buf, k, *coords, 0)
                buf[k+15] = alpha if j in (0, 3) else 0
        assert cpu.mem_read((dest-4) & 0x1FFFFF, 136) == b"ZZZZ"+buf+b"ZZZZ"
        count += 1
    assert count == 600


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
    print("223 raw words, 4 relocations, 600 guest cases per image")
