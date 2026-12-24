#!/usr/bin/env python3
"""Verify Init observable accesses and the Debugger TLB snapshot consumer."""
from pathlib import Path
import runpy
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_MEM_WRITE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"


def words(*values):
    return struct.pack(f">{len(values)}I", *values)


def machine(section, rom):
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    base, data = sections[section]
    assert data == (GAME / "conker.us.bin").read_bytes()[rom:rom+len(data)]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(base, 0x40000)
    cpu.mem_write(base, data)
    cpu.mem_map(0, 0x100000)
    cpu.reg_write(reg.UC_MIPS_REG_SP, 0x800F0000)
    return cpu


def execute(cpu, start, end):
    cpu.emu_start(start, end, count=10000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == end
    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x800F0000


def check_init():
    cpu = machine(".init", 0x1000)
    # The uncached device address is backed only by private emulated RAM.
    cpu.mem_map(0x1C000000, 0x1000)
    accesses = []

    def record(uc, access, address, size, value, user):
        accesses.append((address & 0x1FFFFFFF, size, value if access == UC_MEM_WRITE else None))

    cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, record)
    stop = 0x10001000
    cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
    execute(cpu, 0x100038E0, stop)
    assert accesses == [(0x38070, 4, 0xBC000C02), (0x38074, 2, 0x4040),
                        (0x1C000C02, 2, 0x4040)], accesses

    sites = (0x100013FC, 0x1000146C, 0x10001530, 0x100080BC)
    count = 0
    for site in sites:
        assert cpu.mem_read(site-8, 16) == words(0x0C000508, 0, 0x0C0016F8, 0)
        for length in (1, 2, 31, 128, 512):
            for tail in range(8):
                accesses.clear()
                start = 0x80060001
                end = start + length - 1
                bits = (length-1)*8 + (tail or 8)
                cpu.mem_write(0x3BE70, words(start, 0, bits << 16, end))
                cpu.mem_write(0x60000, b"\xCD"*(length+2))
                execute(cpu, site, site + 8)
                assert cpu.reg_read(reg.UC_MIPS_REG_V0) == end + 1
                expected = [(0x3BE70, 4, None), (0x3BE7C, 4, None)]
                expected += [(0x60001+i, 1, 255) for i in range(length)]
                expected.append((0x3BE78, 2, None))
                if tail:
                    expected.append((0x60000+length, 1, (1 << tail)-1))
                assert accesses == expected, (hex(site), bits, accesses[:5])
                result = b"\xCD" + b"\xFF"*(length-1) + bytes([(1 << (tail or 8))-1, 0xCD])
                assert cpu.mem_read(0x60000, length+2) == result
                count += 1
    # Overlap the destination with each input in turn. The endpoint must
    # survive its own overwrite, while the count must reflect the fill.
    overlaps = 0
    for site in sites:
        for offset, length, bits, tail in ((0, 4, 3, 3), (8, 2, 8, 7), (12, 4, 3, 3)):
            start = 0x8003BE70 + offset
            end = start + length - 1
            initial = words(start, 0, bits << 16, end)
            cpu.mem_write(0x3BE70, initial)
            accesses.clear()
            execute(cpu, site, site + 8)
            expected = [(0x3BE70, 4, None), (0x3BE7C, 4, None)]
            expected.extend((0x3BE70+offset+i, 1, 255) for i in range(length))
            expected += [(0x3BE78, 2, None), (0x3BE70+offset+length-1, 1, (1 << tail)-1)]
            assert accesses == expected, (hex(site), offset, accesses)
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == end + 1
            result = bytearray(initial)
            result[offset:offset+length] = b"\xFF"*(length-1) + bytes([(1 << tail)-1])
            assert cpu.mem_read(0x3BE70, 16) == result
            overlaps += 1
    print(overlaps, "bitmap input overlaps verified")
    print("Three ordered MMIO setup stores and", count, "bitmap caller comparisons")


def check_debugger():
    cpu = machine(".debugger", 0x255880)
    # Intercept only the CP0 instructions. The guest selects each index and
    # runs the stores, pointer updates, loop branch and caller unmodified.
    fields = (2, 3, 10, 5)
    trace = []
    index = None

    def coprocessor(uc, pc, size, user):
        nonlocal index
        word = int.from_bytes(uc.mem_read(pc, 4), "big")
        if word == 0x40880000:
            index = uc.reg_read(reg.UC_MIPS_REG_T0)
            trace.append(("index", index))
        elif word == 0x42000001:
            trace.append(("read", index))
        else:
            rt, rd = (word >> 16) & 31, (word >> 11) & 31
            assert word == 0x40000000 | (rt << 16) | (rd << 11)
            trace.append((rd, index))
            uc.reg_write(reg.UC_MIPS_REG_0 + rt, entries[index][fields.index(rd)])
        uc.reg_write(reg.UC_MIPS_REG_PC, pc + 4)

    for pc in (0x16003674, 0x16003680, 0x16003694, 0x1600369C, 0x160036A4, 0x160036AC):
        cpu.hook_add(UC_HOOK_CODE, coprocessor, begin=pc, end=pc)
    snapshots = []

    def capture(uc, pc, size, user):
        snapshots.append(bytes(uc.mem_read(0x160038AC, 512)))

    cpu.hook_add(UC_HOOK_CODE, capture, begin=0x16000BA4, end=0x16000BA4)
    cpu.mem_write(0xF0050, words(0x80080000))
    expected = [(op, i) for i in range(32) for op in ("index", "read", *fields)]
    cases = [(0x15000000 + i*8192 + half*4096 + 92, valid)
             for i in range(32) for half in range(2) for valid in (0, 1)]
    cases += [(0x15100000, 0), (0x80000180, 1)]
    for pc, valid in cases:
        trace.clear()
        entries = [[i*16, i*16+4, 0x15000000+i*8192, i*8192] for i in range(32)]
        slot, half = (pc >> 13) & 31, (pc >> 12) & 1
        # The opposite half always has the opposite validity.
        entries[slot][half] |= valid << 1
        entries[slot][1-half] |= (1-valid) << 1
        saved = entries[15].copy()
        entries[15] = [0x10, 0x20, 0x77000000, 0x30]
        cpu.mem_write(0x3C8E8, words(*saved))
        cpu.mem_write(0x8011C, words(pc))
        cpu.mem_write(0x160038AC, b"\xCD"*512)
        cpu.mem_write(0x16003AF0, words(0xFFFFFFFF))
        snapshots.clear()
        execute(cpu, 0x16000B9C, 0x16000D2C)
        assert trace == expected
        assert snapshots == [b"".join(words(*column) for column in zip(*entries))]
        entries[15] = saved
        for offset in (0, 1, 2, 3):
            assert cpu.mem_read(0x160038AC + 128*offset, 128) == words(*(r[offset] for r in entries))
        assert cpu.mem_read(0x16003AF0, 4) == words(valid), hex(pc)
    print(len(cases), "Debugger snapshot and caller comparisons")


if __name__ == "__main__":
    check_init()
    check_debugger()
