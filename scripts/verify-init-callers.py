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
    "build/src/init_4470.c.o": [
        ("func_10004470", 164, 21), ("func_10004514", 352, 16),
        ("func_10004674", 112, 5), ("func_100046E4", 296, 7),
    ],
    "build/src/init_B1B0.c.o": [("func_1000DE1C", 168, 4)],
    "build/src/init_EB00.c.o": [("func_1000FE88", 104, 1)],
}
PI_MANAGER, CREATE_THREAD = 0x100030A0, 0x100037F0
INVALIDATE, DMA, RECEIVE = 0x10022D10, 0x10024920, 0x10023440
RESET, COLLECT, DISPATCH, RELEASE = 0x1000DEC4, 0x1000B548, 0x1000D96C, 0x100111C8
STACK, STOP = 0x80180000, 0x10030000


def check_boot_calls(sections):
    # Direct references only. Do not infer that every runtime caller is known.
    expected = {0x15007830: [0x10001404], 0x10008180: [0x150078B4],
                0x100046E4: [0x1000830C, 0x1000835C]}
    actual = {target: [] for target in expected}
    for name in (".init", ".game", ".debugger"):
        base, code = sections[name]
        for i, (word,) in enumerate(struct.iter_unpack(">I", code)):
            if word >> 26 == 3:
                pc = base + 4*i
                target = ((pc + 4) & 0xF0000000) | ((word & 0x03FFFFFF) << 2)
                if target in actual:
                    actual[target].append(pc)
    assert actual == expected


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
        if pc in (PI_MANAGER, CREATE_THREAD):
            calls.append((pc, a, b, c, d))
            if pc == CREATE_THREAD:
                uc.emu_stop()
                return
        elif pc == INVALIDATE:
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

    for pc in (STOP, PI_MANAGER, CREATE_THREAD, INVALIDATE, DMA, RECEIVE, RESET, COLLECT, DISPATCH, RELEASE):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)

    def call(pc, *args):
        calls.clear()
        cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        for i, arg in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, arg)
        cpu.emu_start(pc, 0, count=6000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    # Enter through the startup routine. Run osCreateMesgQueue itself and
    # stop at osCreateThread after its delay instruction has set the argument.
    cpu.mem_write(0x38950, bytes([0xA5])*24)
    cpu.mem_write(0x3A570, b"\xff\xff")
    cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
    cpu.reg_write(reg.UC_MIPS_REG_A0, 0x1234)
    cpu.emu_start(0x100010F8, 0, count=500)
    assert calls == [(PI_MANAGER, 150, 0x800388B0, 0x800380E0, 200),
                     (CREATE_THREAD, 0x80031AE0, 3, 0x10001194, 0x1234)]
    for i in range(3):
        queue = struct.unpack(">6I", cpu.mem_read(0x38908 + 24*i, 24))
        assert queue == (0x8002BDF0, 0x8002BDF0, 0, 0, 1, 0x800388F8 + 4*i)
    assert struct.unpack(">6I", cpu.mem_read(0x388C8, 24)) == (
        0x8002BDF0, 0x8002BDF0, 0, 0, 300, 0x80038400)
    assert cpu.mem_read(0x38950, 24) == bytes([0xA5])*24
    assert cpu.mem_read(0x3A570, 2) == bytes(2)

    cpu.mem_write(0x2BE00, struct.pack(">I", 0x80100000))
    for thread in range(2, 8):
        cpu.mem_write(0x100014, struct.pack(">I", thread))
        queue = 0x80038908 + 24*(thread-3 if 3 <= thread <= 6 else 0)
        call(0x10004514, 0x4000, 0x80080000, 200, 1)
        assert calls == [(INVALIDATE, 0x80080000, 200),
                         (DMA, STACK-28, 0, 0, 0x4000, 0x80080000, 200, queue),
                         (RECEIVE, queue, 0, 1)]
        if thread == 6:
            assert queue == 0x80038950

    # Synthetic submissions only. Byte loads and stores wrap at 256 even
    # though the two comparison constants in the linked code are 299 and 300.
    cpu.mem_write(0x100014, struct.pack(">I", 3))
    for i in range(257):
        call(0x10004514, 0x4000, 0x80080000, 200, 0)
        assert calls == [(INVALIDATE, 0x80080000, 200),
                         (DMA, 0x80038950 + 24*(i % 256), 0, 0, 0x4000, 0x80080000, 200, 0x800388C8)]
        assert cpu.mem_read(0x3A570, 2) == bytes([(i+1) % 256])*2
    for count in (0, 1, 7, 255):
        cpu.mem_write(0x3A570, bytes([19, count]))
        call(0x10004674)
        assert calls == [(RECEIVE, 0x800388C8, 0, 1)] * count
        assert cpu.mem_read(0x3A570, 2) == bytes([19, 0])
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
    check_boot_calls(sections)
    reference = (GAME / "conker.us.bin").read_bytes()[0x1000:0x1000+164048]
    assert sections[".init"] == (0x10001000, reference)
    for image in (reference, sections[".init"][1]):
        exercise(image)
    print("299 raw words, 54 relocations, 334 Init cases per image")
