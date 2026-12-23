"""Probe the route fallback in func_150538CC through both actor dispatchers."""

from itertools import product
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_S0, UC_MIPS_REG_SP, UC_MIPS_REG_V0


GAME = Path(__file__).resolve().parents[1] / "conker"
SP = 0x801F0000
ACTOR = 0x800CC2D0 + 0x32C
TARGET = ACTOR + 0x32C
TABLE = 0x80130000
RECORD = TABLE + 0x84
FALLBACK = 0x15053BE4
DIRECT = 0x15053BF4


def machine(image):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    return cpu


def check_switches(image):
    # Enter each bounds check independently, including inner slots masked
    # by the outer switch. Stop before executing any case body.
    cpu = machine(image)
    default = 0x15054158
    outer = {k: 0x15053F9C for k in (2, 12, 18)}
    outer.update({k: 0x15054034 for k in (3, 4, 5, 6, 9, 10, 11, 13, 15, 17)})
    inner = {k: 0x15054080 for k in (4, 5, 9, 10, 13)}
    inner.update({k: 0x150540F4 for k in (3, 6, 11, 17)})
    for stop in {default, *outer.values(), *inner.values()}:
        cpu.hook_add(UC_HOOK_CODE, lambda u, *_: u.emu_stop(), begin=stop, end=stop)
    cpu.reg_write(UC_MIPS_REG_S0, ACTOR)
    for entry, cases in ((0x15053F78, outer), (0x15054058, inner)):
        for kind in (*range(21), 0xFFFF):
            cpu.reg_write(UC_MIPS_REG_V0, kind)
            cpu.emu_start(entry, 0x150548D8, count=16)
            if cpu.reg_read(UC_MIPS_REG_PC) != cases.get(kind, default):
                raise ValueError(f"unexpected switch destination at {entry:#x} for {kind}")


def probe(image, entry, kind, age, distance, mode, flags, value, tag):
    cpu = machine(image)

    def put(address, fmt, *values):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def get(address, fmt):
        data = cpu.mem_read(address & 0x1FFFFFFF, struct.calcsize(">" + fmt))
        return struct.unpack(">" + fmt, data)[0]

    # Isolate the callback from route geometry. Keep the real record lookup
    # and target search. The supplied tangent points toward actor 2 for kind 14.
    put(0x15087350, "II", 0x03E00008, 0)
    put(0x800872A0, "I", TABLE)
    put(0x800D2398, "BB", 2, 0)
    put(0x8008FDBC, "H", flags)
    put(TABLE, "f", 1.0)
    put(TABLE + 0x2F, "BBB", 7, 0, 2)
    put(RECORD, "f", 0.5)
    put(RECORD + 0x0C, "f", 1.0)
    put(RECORD + 0x31, "B", 1)
    put(ACTOR, "I", 4)
    put(ACTOR + 0x278, "H", kind)
    put(ACTOR + 0x81, "B", age)
    put(ACTOR + 0x221, "b", -1 if mode == "search" else 2)
    put(TARGET + 0x14, "f", distance)
    put(TARGET + 0x31C, "I", 0x80140000)
    put(0x80140120, "B", mode == "inactive")
    put(TARGET + 0x125, "B", mode == "immune")

    wrapper = entry == 0x15022998
    frame = SP - (0x18 if wrapper else 0) - 0xF8
    put(frame + 0xC4, "f", value)
    put(frame + 0xBC, "I", tag)
    cpu.reg_write(UC_MIPS_REG_SP, SP)
    cpu.reg_write(UC_MIPS_REG_S0, ACTOR)
    cpu.reg_write(UC_MIPS_REG_A0, ACTOR if wrapper else 0)
    for stop in (FALLBACK, DIRECT):
        cpu.hook_add(UC_HOOK_CODE, lambda u, *_: u.emu_stop(), begin=stop, end=stop)
    cpu.emu_start(entry, 0x150548D8, count=5000)
    if cpu.reg_read(UC_MIPS_REG_SP) != frame or get(frame + 0xDC, "I") != 1:
        raise ValueError("unexpected callback frame or record index")
    return (cpu.reg_read(UC_MIPS_REG_PC), get(RECORD, "f"),
            get(RECORD + 0x2F, "B"), get(ACTOR + 0x221, "b"))


def verify(path):
    image = path.read_bytes()
    check_switches(image)
    count = 0
    for entry, flags, value, tag in product(
            (0x15022998, 0x1504AB00), (0, 64), (0.25, 0.75), (0x112, 0x2A5)):
        cached = (FALLBACK, 0.5 + (value - 0.5) / 8, tag & 255, 2)
        reset = (FALLBACK, 0.5, int(bool(flags)), -1)
        cases = [
            (14, 10, 1, "cached", cached),
            (13, 9, 1, "cached", cached),
            (13, 10, 1000, "cached", (DIRECT, 0.5, 0, 2)),
            (13, 10, 1001, "cached", cached),
            (13, 10, 1, "cached", (DIRECT, 0.5, 0, 2)),
            (14, 10, 1, "immune", reset),
            (14, 10, 1, "inactive", reset),
            (14, 10, 0, "search", reset),
            (14, 10, 1, "search", (FALLBACK, 0.5625, 7, -1)),
        ]
        for kind, age, distance, mode, expected in cases:
            args = (entry, kind, age, distance, mode, flags, value, tag)
            actual = probe(image, *args)
            if actual != expected:
                raise ValueError(f"{path} {args}: {actual} != {expected}")
            count += 1
    print(f"{path}: {count} route and 44 switch checks passed")


if __name__ == "__main__":
    verify(GAME / "conker.us.bin")
    verify(GAME / "build/conker.us.bin")
