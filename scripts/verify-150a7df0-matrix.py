"""Check the handwritten rotation matrix call frame and N64 fixed-point output."""

from itertools import product
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg


GAME = Path(__file__).resolve().parents[1] / "conker"
ENTRY = 0x150A7DF0
SITES = (0x1512C970, 0x1512CB9C, 0x1512CCF4, 0x1512CF44, 0x1512CF64)
COS, SIN = 0x15047C00, 0x15047D60
SP, OUT = 0x801F0000, 0x80120000
SAVED = tuple(reg.UC_MIPS_REG_F20 + i for i in range(0, 12, 2))


def bits(value):
    return struct.unpack(">I", struct.pack(">f", value))[0]


def single(value):
    return struct.unpack(">f", struct.pack(">f", value))[0]


def expected_matrix(cx, sx, cy, sy, cz, sz):
    # Use the guest trig results and round each intermediate product to float.
    ss, cs = single(sx * sy), single(cx * sy)
    rows = (
        cy * cz, cy * sz, -sy, 0,
        single(ss * cz) - single(cx * sz), single(ss * sz) + single(cx * cz), sx * cy, 0,
        single(cs * cz) + single(sx * sz), single(cs * sz) - single(sx * cz), cx * cy, 0,
        0, 0, 0, 1,
    )
    fixed = [int(single(v) * 65536) for v in rows]
    return struct.pack(">32H", *(v >> shift & 65535 for shift in (16, 0) for v in fixed))


def verify(path):
    image = path.read_bytes()
    game = image[0x2D4B0:0x2275E0]
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF)
    sites = tuple(0x15000000 + 4*i for i, (w,) in enumerate(struct.iter_unpack(">I", game))
                  if w == jal)
    if sites != SITES:
        raise ValueError(f"unexpected call sites {sites}")
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, game)
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    read, write = cpu.reg_read, cpu.reg_write
    calls, results = [], []

    def enter(u, address, *_):
        calls.append((address, read(reg.UC_MIPS_REG_SP), read(reg.UC_MIPS_REG_F12) & 0xFFFFFFFF))

    def leave(u, address, *_):
        raw = read(reg.UC_MIPS_REG_F0) & 0xFFFFFFFF
        results.append(struct.unpack(">f", struct.pack(">I", raw))[0])

    for target in (COS, SIN):
        cpu.hook_add(UC_HOOK_CODE, enter, begin=target, end=target)
    for offset, (word,) in enumerate(struct.iter_unpack(">I", image[0xD52A0:0xD5500])):
        if word >> 26 == 3:
            resume = ENTRY + offset * 4 + 8
            cpu.hook_add(UC_HOOK_CODE, leave, begin=resume, end=resume)

    count = 0
    canary = b"\xA5" * 8
    for site, x, y, z in product(SITES, (-90, 0, 17.5, 180), (-45, 0, 90, 315), (-360, 0, 30, 135)):
        calls.clear()
        results.clear()
        cpu.mem_write(0x11FFF8, canary * 10)
        cpu.mem_write(0x1F0000 - 56, canary * 8)
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_A0, OUT)
        write(reg.UC_MIPS_REG_A1, bits(x))
        write(reg.UC_MIPS_REG_A2, bits(y))
        write(reg.UC_MIPS_REG_A3, bits(z))
        # Two delay slots fetch angle Z from different source registers.
        for address, register, offset in ((SITES[2], reg.UC_MIPS_REG_V0, 0x14),
                                          (SITES[4], reg.UC_MIPS_REG_S0, 0x5EC)):
            if site == address:
                write(register, 0x80130000)
                write(reg.UC_MIPS_REG_A3, bits(99))
                cpu.mem_write(0x130000 + offset, struct.pack(">f", z))
        for i, register in enumerate(SAVED):
            write(register, bits(100 + i))
        cpu.emu_start(site, site + 8, count=5000)
        expected = [(target, SP - 48, bits(angle * single(0.017453292519943295)))
                    for angle in (x, y, z) for target in (COS, SIN)]
        if calls != expected or len(results) != 6:
            raise ValueError(f"trig call sequence at {site:#x}: {calls} {results}")
        if read(reg.UC_MIPS_REG_PC) != site + 8 or read(reg.UC_MIPS_REG_SP) != SP:
            raise ValueError("return address or stack mismatch")
        if any(read(r) & 0xFFFFFFFF != bits(100 + i) for i, r in enumerate(SAVED)):
            raise ValueError("saved single register mismatch")
        if cpu.mem_read(0x1F0000 - 56, 8) != canary or cpu.mem_read(0x1F0000, 8) != canary:
            raise ValueError("stack boundary changed")
        if cpu.mem_read(0x11FFF8, 80) != canary + expected_matrix(*results) + canary:
            raise ValueError(f"matrix mismatch for {x}, {y}, {z} at {site:#x}")
        count += 1
    print(f"{path}: {count} rotation matrix checks passed")


if __name__ == "__main__":
    verify(GAME / "conker.us.bin")
    verify(GAME / "build/conker.us.bin")
