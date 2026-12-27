#!/usr/bin/env python3
"""Exercise the US timed-effect call window, wrapper and record constructor."""
from pathlib import Path
import struct
import sys

from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2,
                                UC_MIPS_REG_A3, UC_MIPS_REG_V0, UC_MIPS_REG_RA,
                                UC_MIPS_REG_SP, UC_MIPS_REG_PC)

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

CALLER, ENTRY, CREATE = 0x15027804, 0x150AF738, 0x1515FF74
ALLOCATE, COPY = 0x15167A68, 0x10022EC0
STACK, RECORD = 0x40000, 0x60000
ARGS = (UC_MIPS_REG_A0, UC_MIPS_REG_A1, UC_MIPS_REG_A2, UC_MIPS_REG_A3)


def main():
    rom = (ROOT / "conker/conker.us.bin").read_bytes()
    elf = (ROOT / "conker/build/conker.us.elf").read_bytes()
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_map(COPY & ~0xFFF, 0x1000)
    for address, size in [(CALLER, 32), (ENTRY, 88), (CREATE, 120)]:
        offset = 0x2D4B0 + address - 0x15000000
        data = rom[offset:offset + size]
        if address != CALLER:
            start = elf_slot_offset(elf, address, size)
            assert data == elf[start:start + size]
        cpu.mem_write(address, data)

    def stop_at_target(machine, address, size, data):
        if address == target:
            machine.emu_stop()

    cpu.hook_add(UC_HOOK_CODE, stop_at_target)
    target = None

    def run(start, stop):
        nonlocal target
        target = stop
        cpu.emu_start(start, 0, count=128)
        assert cpu.reg_read(UC_MIPS_REG_PC) == stop

    def args():
        return tuple(cpu.reg_read(reg) for reg in ARGS)

    for selector in range(256):
        for duration in (-32768, -1, 0, 1, 32767):
            for success in (False, True):
                cpu.reg_write(UC_MIPS_REG_SP, STACK)
                cpu.mem_write(STACK - 96, b"\xa5" * 96)
                cpu.mem_write(STACK + 0x662, struct.pack(">h", duration))
                cpu.mem_write(STACK + 0x773, bytes([selector]))
                run(CALLER, ENTRY)
                assert args()[:3] == (duration & 0xFFFFFFFF, selector, 1)
                run(ENTRY, CREATE)
                assert args() == (STACK - 8, 0, selector, 1)
                header = struct.pack(">4Bh2B", 1, 255, 2, 0xA5, duration, 0, 0xA5)
                assert cpu.mem_read(STACK - 8, 8) == header
                run(CREATE, ALLOCATE)
                assert args() == (0x34, 1, 24, 1)
                assert struct.unpack(">II", cpu.mem_read(STACK - 72 + 16, 8)) == (selector, 1)
                cpu.reg_write(UC_MIPS_REG_V0, RECORD if success else 0)
                if success:
                    run(cpu.reg_read(UC_MIPS_REG_RA), COPY)
                    assert args()[:3] == (RECORD + 14, STACK - 8, 8)
                    assert cpu.mem_read(STACK - 8, 8) == header
                    cpu.mem_write(RECORD + 14, header)
                    cpu.reg_write(UC_MIPS_REG_V0, RECORD + 14)
                run(cpu.reg_read(UC_MIPS_REG_RA), CALLER + 32)
                assert cpu.reg_read(UC_MIPS_REG_SP) == STACK
                assert cpu.reg_read(UC_MIPS_REG_V0) == (RECORD if success else 0)
    print("2,560 US caller and constructor cases passed with allocation and copy modeled")


if __name__ == "__main__":
    main()
