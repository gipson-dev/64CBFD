"""Reproduce the stack-dependent bounds in Note 3852 with Unicorn MIPS32."""

from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_MEM_READ, UC_MEM_WRITE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_A3, UC_MIPS_REG_PC
from unicorn.mips_const import UC_MIPS_REG_S0, UC_MIPS_REG_SP, UC_MIPS_REG_V0


GAME = Path(__file__).resolve().parents[1] / "conker"
SP = 0x801F0000
ACTOR = 0x80110000


def bounds(image, state, actor_id, water, motion, residue, entry=0x15044380):
    # Fresh CPU and zeroed RAM per case. All three position arguments are zero.
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    cpu.reg_write(UC_MIPS_REG_SP, SP)
    if entry == 0x15044380:
        cpu.reg_write(UC_MIPS_REG_A3, ACTOR)
    actor = ACTOR & 0x1FFFFFFF
    cpu.mem_write(actor, struct.pack(">IB", state, actor_id))
    cpu.mem_write(actor + 0xAD, bytes([water]))
    cpu.mem_write(actor + 0x28, struct.pack(">f", motion))
    cpu.mem_write(0x8FD8C, bytes([2]))
    # Caller frame 0x68, bounds frame 0x30, player slot at sp + 0x20.
    outer = {0x15044380: 0, 0x15058898: 0x80, 0x1504FD30: 0,
             0x1512BB10: 0x3A8, 0x15133094: 0}[entry]
    if entry in (0x15058898, 0x1504FD30):
        # Floor function entry or the channel-update window of func_1504CB98.
        cpu.reg_write(UC_MIPS_REG_A0 if entry == 0x15058898 else UC_MIPS_REG_S0, ACTOR)
        cpu.mem_write(actor + 0xF8, struct.pack(">I", 4))
        cpu.mem_write(actor + 0x31C, struct.pack(">I", 0x80130000))
    elif entry == 0x1512BB10:
        cpu.reg_write(UC_MIPS_REG_A0, ACTOR)
        cpu.mem_write(actor + 0x3D0, struct.pack(">II", 0x80120000, 0x80130000))
        cpu.mem_write(actor + 0x23C, b"\x01")
        cpu.mem_write(actor + 0x354, struct.pack(">f", 80))
        # The camera probe starts at sp+0x74. Its byte +4 is in pad04.
        cpu.mem_write((SP & 0x1FFFFFFF) - outer + 0x78, bytes([actor_id]))
    elif entry == 0x15133094:
        # Successful callback branch in func_15132DDC builds a mode-4 probe.
        cpu.reg_write(UC_MIPS_REG_S0, ACTOR)
        cpu.reg_write(UC_MIPS_REG_V0, 1)
        cpu.mem_write(actor + 0x60, struct.pack(">I", 4))
        # The mode-4 dimension provider scales the halfword height by six.
        cpu.mem_write(actor + 0x10, struct.pack(">f", 60))
    slot = (SP & 0x1FFFFFFF) - outer - 0x68 - 0x30 + 0x20
    cpu.mem_write(slot, struct.pack(">i", residue))
    cpu.mem_write(0xCBDD8, b"\xff" * 8)
    accesses = []

    def watch(machine, access, address, width, value, context):
        accesses.append((machine.reg_read(UC_MIPS_REG_PC), access, width))

    cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, watch, begin=slot, end=slot+3)
    cpu.emu_start(entry, 0x150443F8, count=30000)
    if entry != 0x15044380:
        expected = []
        if entry in (0x15058898, 0x1504FD30):
            expected = [(0x150217B0, UC_MEM_WRITE, 4), (0x15021D94, UC_MEM_READ, 4)]
            if cpu.mem_read(slot, 4) != struct.pack(">I", ACTOR):
                raise ValueError("channel helper did not leave the actor pointer")
        if entry != 0x15133094:
            expected.append((0x150446CC, UC_MEM_READ, 4))
        if accesses != expected:
            raise ValueError((hex(entry), accesses, expected))
    if cpu.reg_read(UC_MIPS_REG_PC) != 0x150443F8 or cpu.reg_read(UC_MIPS_REG_SP) != SP - outer - 0x68:
        raise RuntimeError("bounds call did not return to func_15044380")
    return struct.unpack(">ff", cpu.mem_read(0xCBDD8, 8))


def verify(path):
    image = path.read_bytes()
    # Cover every aligned direct Game JAL into the wall check and its bounds helper.
    game = image[0x2D4B0:0x2275E0]
    for callee, sites in [(0x15044380, [0x1504FF9C, 0x15058B68, 0x1512BEBC, 0x151331A8]),
                          (0x15044660, [0x150443F0])]:
        jal = 0x0C000000 | ((callee >> 2) & 0x3FFFFFF)
        actual = [0x15000000 + 4*i for i, (word,) in enumerate(struct.iter_unpack(">I", game))
                  if word == jal]
        if actual != sites:
            raise ValueError((hex(callee), actual, sites))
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
    for entry, actor_id, expected in [
        (0x15058898, 0x25, [reduced]*4),
        (0x1504FD30, 0x25, [reduced]*4),
        (0x1512BB10, 0x25, [(30, 45), (60, 30), (60, 30), (30, 45)]),
        (0x1512BB10, 0, [(60, 30)]*4),
        (0x15133094, 0, [(360, 180)]*4),
    ]:
        actual = [bounds(image, 0x2C, actor_id, 0, 1, residue, entry)
                  for residue in (-1, 0, 1, 2)]
        if actual != expected:
            raise ValueError((hex(entry), actual, expected))
    print(f"{path}: 20 bounds and 20 upstream checks passed")


if __name__ == "__main__":
    verify(GAME / "conker.us.bin")
    verify(GAME / "build/conker.us.bin")
