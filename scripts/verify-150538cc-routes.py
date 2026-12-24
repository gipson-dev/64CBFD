"""Probe the route fallback in func_150538CC through both actor dispatchers."""

from itertools import product
from pathlib import Path
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_MEM_READ, UC_MEM_WRITE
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


def fixture(image, kind, age, distance, mode, flags):
    cpu = machine(image)

    def put(address, fmt, *values):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def get(address, fmt):
        data = cpu.mem_read(address & 0x1FFFFFFF, struct.calcsize(">" + fmt))
        return struct.unpack(">" + fmt, data)[0]

    # Two parallel lanes span Z=-50 to Z=50. At t=0 the center is at the origin.
    routes = 0x80150000
    put(0x800D2350, "I", routes)
    put(0x800BE9E4, "I", 1)
    for i in range(4):
        put(routes + i*16, "hhh3x5B", (1-i)*100, 0, -50, i+4, 255, 255, 255, 255)
        put(routes + (i+4)*16, "hhh8xB", (1-i)*100, 0, 50, 4)
    put(RECORD + 0x2B, "4B", 0, 1, 2, 3)
    put(RECORD + 0x33, "B", 1)
    put(0x800872A0, "I", TABLE)
    put(0x800D2398, "BB", 2, 0)
    put(0x8008FDBC, "H", flags)
    put(TABLE, "f", 1.0)
    put(TABLE + 0x2F, "BBB", 7, 0, 2)
    put(RECORD, "f", 0.5)
    put(RECORD + 0x31, "B", 1)
    put(ACTOR, "I", 4)
    put(ACTOR + 0x278, "H", kind)
    put(ACTOR + 0x81, "B", age)
    put(ACTOR + 0x221, "b", -1 if mode == "search" else 2)
    put(TARGET + 0x14, "f", distance)
    put(TARGET + 0x31C, "I", 0x80140000)
    put(0x80140120, "B", mode == "inactive")
    put(TARGET + 0x125, "B", mode == "immune")

    return cpu, put, get


def probe(image, entry, kind, age, distance, mode, flags, value, tag):
    cpu, put, get = fixture(image, kind, age, distance, mode, flags)
    wrapper = entry == 0x15022998
    frame = SP - (0x18 if wrapper else 0) - 0xF8
    put(frame + 0xC4, "f", value)
    put(frame + 0xBC, "I", tag)
    cpu.reg_write(UC_MIPS_REG_SP, SP)
    cpu.reg_write(UC_MIPS_REG_S0, ACTOR)
    cpu.reg_write(UC_MIPS_REG_A0, ACTOR if wrapper else 0)
    for stop in (FALLBACK, DIRECT):
        cpu.hook_add(UC_HOOK_CODE, lambda u, *_: u.emu_stop(), begin=stop, end=stop)
    cpu.emu_start(entry, 0x150548D8, count=20000)
    if cpu.reg_read(UC_MIPS_REG_SP) != frame or get(frame + 0xDC, "I") != 1:
        raise ValueError("unexpected callback frame or record index")
    return (cpu.reg_read(UC_MIPS_REG_PC), get(RECORD, "f"),
            get(RECORD + 0x2F, "B"), get(ACTOR + 0x221, "b"))


def lifecycle(image, entry, shared, value, tag):
    """Run five callback visits on one machine without seeding either stack word."""
    cpu, put, get = fixture(image, 13, 10, -1, "search", 0)
    other = TARGET + 0x32C
    second = RECORD + 0x84
    put(0x800D2398, "B", 3)
    put(second + 0x2B, "4B", 0, 1, 2, 3)
    put(second + 0x31, "B", 3)
    put(second + 0x33, "B", 1)
    put(other, "I", 4)
    put(other + 0x278, "H", 13)
    put(other + 0x81, "B", 10)
    put(other + 0x221, "b", -1)
    # Set positive countdowns to follow the non-expiring callback path.
    for actor in (ACTOR, other):
        put(actor + 0x83, "B", 10)
        put(actor + 0x1CA, "B", 1)

    wrapper = entry == 0x15022998
    resume = 0x150229D4 if wrapper else 0x1504AB34
    frame = SP - (0x18 if wrapper else 0) - 0xF8
    base = frame & 0x1FFFFFFF
    accesses, visited = [], []

    def observe(machine, access, address, width, data, context):
        if address in (base + 0xBC, base + 0xC4):
            accesses.append((machine.reg_read(UC_MIPS_REG_PC), access, address - base, width))

    cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, observe, begin=base+0xBC, end=base+0xC7)
    cpu.hook_add(UC_HOOK_CODE, lambda u, pc, *_: visited.append(pc))
    search = [(0x15088510, UC_MEM_WRITE, 0xC4, 4), (0x15088518, UC_MEM_WRITE, 0xBC, 4)]
    reuse = [(0x15053BB4, UC_MEM_READ, 0xC4, 4), (0x15053BD8, UC_MEM_READ, 0xBC, 4)]
    reset = [(0x15053B08, UC_MEM_WRITE, 0xBC, 4), (0x15053B10, UC_MEM_WRITE, 0xC4, 4)]

    def visit(actor, stack, cache, expected, searches):
        accesses.clear()
        visited.clear()
        cpu.reg_write(UC_MIPS_REG_SP, stack)
        cpu.reg_write(UC_MIPS_REG_S0, actor)
        cpu.reg_write(UC_MIPS_REG_A0, actor if wrapper else 0)
        cpu.emu_start(entry, resume, count=20000)
        if (visited[-2:] != [0x150548D0, 0x150548D4] or
                cpu.reg_read(UC_MIPS_REG_SP) != stack - (0x18 if wrapper else 0) or
                visited.count(0x15087350) != 1 or 0x15088F30 not in visited or
                visited.count(0x150883B0) != searches or
                visited.count(DIRECT) != int(cache > 0 and searches == 1) or
                visited.count(FALLBACK) != int(searches == 0) or
                get(actor + 0x221, "b") != cache or accesses != expected):
            raise ValueError((hex(entry), shared, cache, visited[-4:], accesses))

    visit(ACTOR, SP, 2, search, 1)
    put(TABLE, "f", value)
    put(TABLE + 0x2F, "B", tag)
    visit(other, SP if shared else SP - 0x2000, 2, search if shared else [], 1)
    put(TABLE, "f", 1.0)
    put(TABLE + 0x2F, "B", 7)
    put(TARGET + 0x14, "f", -1002)
    visit(ACTOR, SP, 2, reuse, 0)
    source, label = (value, tag) if shared else (1.0, 7)
    if (get(RECORD, "f"), get(RECORD + 0x2F, "B")) != (0.5 + (source - 0.5) / 8, label):
        raise ValueError("cached route did not follow the last writer to this stack")
    put(TARGET + 0x125, "B", 1)
    visit(ACTOR, SP, -1, reset + reuse, 0)
    if (get(RECORD, "f"), get(RECORD + 0x2F, "B")) != (0.5, 0):
        raise ValueError("immune target was not invalidated")
    # Slot 3 is now nearer than slot 2. The search improves its choice twice.
    put(TARGET + 0x125, "B", 0)
    put(TARGET + 0x14, "f", -2)
    visit(ACTOR, SP, 3, search + search, 1)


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
    for args in product((0x15022998, 0x1504AB00), (False, True), (0.25, 0.75), (9, 11)):
        lifecycle(image, *args)
    print(f"{path}: {count} route, 44 switch and 16 five-visit lifecycle checks passed")


if __name__ == "__main__":
    verify(GAME / "conker.us.bin")
    verify(GAME / "build/conker.us.bin")
