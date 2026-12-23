"""Reproduce the stack-dependent bounds in Note 3852 with Unicorn MIPS32."""

from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_A3, UC_MIPS_REG_PC, UC_MIPS_REG_SP


GAME = Path(__file__).resolve().parents[1] / "conker"
SP = 0x801F0000
ACTOR = 0x80110000


def bounds(image, state, actor_id, water, motion, residue):
    # Fresh CPU and zeroed RAM per case. All three position arguments are zero.
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.reg_write(UC_MIPS_REG_SP, SP)
    cpu.reg_write(UC_MIPS_REG_A3, ACTOR)
    actor = ACTOR & 0x1FFFFFFF
    cpu.mem_write(actor, struct.pack(">IB", state, actor_id))
    cpu.mem_write(actor + 0xAD, bytes([water]))
    cpu.mem_write(actor + 0x28, struct.pack(">f", motion))
    cpu.mem_write(0x8FD8C, bytes([2]))
    # Caller frame 0x68, bounds frame 0x30, player slot at sp + 0x20.
    slot = (SP & 0x1FFFFFFF) - 0x68 - 0x30 + 0x20
    cpu.mem_write(slot, struct.pack(">i", residue))
    cpu.mem_write(0xCBDD8, b"\xff" * 8)
    cpu.emu_start(0x15044380, 0x150443F8, count=1500)
    if cpu.reg_read(UC_MIPS_REG_PC) != 0x150443F8 or cpu.reg_read(UC_MIPS_REG_SP) != SP - 0x68:
        raise RuntimeError("bounds call did not return to func_15044380")
    return struct.unpack(">ff", cpu.mem_read(0xCBDD8, 8))


def verify(path):
    image = path.read_bytes()
    full = (160, 80)
    reduced = (80, 120)
    cases = [
        ((0x2C, 0x25, 0, 1), [reduced, full, full, reduced]),
        ((0x2C, 0x25, 0, 0), [reduced] * 4),
        ((0x2C, 0x25, 1, 1), [full] * 4),
        ((0x2C, 0x26, 0, 1), [full] * 4),
        ((0, 0x25, 0, 1), [(90, 135)] * 4),
    ]
    for args, expected in cases:
        actual = [bounds(image, *args, residue) for residue in (-1, 0, 1, 2)]
        if actual != expected:
            raise ValueError(f"{path} {args}: {actual} != {expected}")
    print(f"{path}: 20 bounds checks passed")


if __name__ == "__main__":
    verify(GAME / "conker.us.bin")
    verify(GAME / "build/conker.us.bin")
