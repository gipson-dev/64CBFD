#!/usr/bin/env python3
"""Check PI chunking, audio ID dispatch and record updates in the Init image."""
import itertools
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
    "build/src/init_4470.c.o": [("func_100046E4", 296, 7)],
    "build/src/init_B1B0.c.o": [("func_1000DE1C", 168, 4)],
    "build/src/init_EB00.c.o": [("func_1000FE88", 104, 1)],
}
INVALIDATE, DMA, RECEIVE = 0x10022D10, 0x10024920, 0x10023440
RESET, COLLECT, DISPATCH, RELEASE = 0x1000DEC4, 0x1000B548, 0x1000D96C, 0x100111C8
STACK, STOP = 0x80180000, 0x10030000


def exercise(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_write(0x10001000, code)
    calls = []

    def hook(uc, pc, size, user):
        if pc == STOP:
            uc.emu_stop()
            return
        a, b, c, d = (uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        sp = uc.reg_read(reg.UC_MIPS_REG_SP)
        if pc == INVALIDATE:
            calls.append((pc, a, b))
        elif pc == DMA:
            extra = struct.unpack(">3I", uc.mem_read(sp-0x80000000+16, 12))
            calls.append((pc, a, b, c, d, *extra))
        elif pc in (RECEIVE, DISPATCH):
            calls.append((pc, a, b, c))
        elif pc == COLLECT:
            assert a == sp + 0x34
            calls.append((pc,))
            if ids:
                uc.mem_write(a-0x80000000, struct.pack(f">{len(ids)}i", *ids))
            uc.reg_write(reg.UC_MIPS_REG_V0, len(ids))
        elif pc == RELEASE:
            calls.append((pc, a))
            # Force a fresh flags read after the callback.
            uc.mem_write(record+16, struct.pack(">I", 0x12340001))
        else:
            assert pc == RESET
            calls.append((pc,))
        uc.reg_write(reg.UC_MIPS_REG_V1, 0xBAD)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (STOP, INVALIDATE, DMA, RECEIVE, RESET, COLLECT, DISPATCH, RELEASE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def call(pc, *args):
        calls.clear()
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        for i, arg in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        cpu.emu_start(pc, 0, count=1500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    cpu.mem_write(0x2BE00, struct.pack(">I", 0x80100000))
    chunk = 0x14000
    for thread, length in itertools.product(range(2, 8), (0, 1, chunk-1, chunk, chunk+1, 2*chunk, 3*chunk+17)):
        cpu.mem_write(0x100014, struct.pack(">I", thread))
        queue = 0x80038908 + 24*(thread-3 if 3 <= thread <= 6 else 0)
        call(0x100046E4, 0x4000, 0x80080000, length)
        expected = [(INVALIDATE, 0x80080000, length)]
        for offset in range(0, length, chunk):
            expected.append((DMA, STACK-24, 0, 0, 0x4000+offset, 0x80080000+offset,
                             min(chunk, length-offset), queue))
            expected.append((RECEIVE, queue, STACK-28, 1))
        assert calls == expected, (thread, length, calls)

    for key, ids in itertools.product((0, 0x5000, 1, 0xFFFF), ((), (9,), (-1, 0, 2), (7, 8, 9))):
        call(0x1000DE1C, key, 4)
        if key & 0xFFF:
            assert calls == [(DISPATCH, 0, key & 0xFFF, 4)]
        else:
            assert calls == [(RESET,), (COLLECT,)] + [(DISPATCH, 0, i, 4) for i in ids if i > 0]

    for index, handle in itertools.product(range(4), (0, 0xFEDC)):
        record = 0x100000 + 48*index
        before = bytearray([0x25]*192)
        struct.pack_into(">H", before, 48*index+36, handle)
        cpu.mem_write(0x100000, bytes(before))
        cpu.mem_write(0x110000, struct.pack(">I", 2))
        result = call(0x1000FE88, 0x80100000, index, 0x80110000)
        assert result == int(index >= 2)
        assert calls == ([(RELEASE, handle)] if index < 2 and handle else [])
        if index < 2:
            struct.pack_into(">I", before, 48*index+16, 0x12340081 if handle else 0x252525A5)
        assert cpu.mem_read(0x100000, 192) == before


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    reference = (GAME / "conker.us.bin").read_bytes()[0x1000:0x1000+164048]
    assert sections[".init"] == (0x10001000, reference)
    for image in (reference, sections[".init"][1]):
        exercise(image)
    print("142 raw words, 12 relocations, 66 Init cases per image")
