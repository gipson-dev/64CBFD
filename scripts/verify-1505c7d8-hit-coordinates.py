"""Check hit coordinates published by func_1505C7D8 on both US images."""

from pathlib import Path

from actor_resource_census import BOXES, resources
import struct

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_READ, UC_HOOK_MEM_WRITE, UC_MEM_WRITE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC, UC_MIPS_REG_F0


GAME = Path(__file__).resolve().parents[1] / "conker"
STACK = 0x801F0000
X = STACK - 0x180 + 0x15C
Z = STACK - 0x180 + 0x154
POINT = 0x800CC2C0
TABLE = 0x80130000
TARGET = 0x800CC2D0 + 0x32C
EFFECT = 0x150C04C0
CALLERS = (0x15050EAC, 0x150544AC, 0x150554A0, 0x15059338, 0x1505D298, 0x150D7B7C)


def require(test, detail):
    if not test:
        raise ValueError(detail)


def probe(image, site, box, group, seed, warm, resource=None):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def put(address, fmt, *values):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def get(address, fmt):
        data = cpu.mem_read(address & 0x1FFFFFFF, struct.calcsize(">" + fmt))
        return struct.unpack(">" + fmt, data)

    def reg(index):
        return cpu.reg_read(UC_MIPS_REG_0 + index)

    def prepare():
        for k, value in [(1, 0x800D0000), (4, source), (5, 25 if reserved else 0x800C0000), (29, STACK)]:
            cpu.reg_write(UC_MIPS_REG_0 + k, value)
        cpu.reg_write(UC_MIPS_REG_F0, 0x3F000000)

    reserved = site == 0x1505D298
    source = 0x800D121C if reserved else 0x800CC2D0
    put(0x800C3E78, "B", 25 if reserved else 0)
    put(0x800D1588 + 4, "I", TABLE + 0x100)
    put(TABLE + 0x100 - 12, "I", TABLE)
    put(source + 4, "B", 1)
    put(source + 0xD0, "B", 1)
    put(source + 0x114, "f", 255)
    put(source + 0x14C, "ff", 0.5 if reserved else 0.25, 0.25)
    put(source + 0x40, "f", 90)
    put(source + 0x14, "fff", 10, 12, 20)
    put(TABLE, "B", 0x11)
    put(TABLE + 9, "BBxhb", 0, 4, 2, 0)
    put(TABLE + 0x24, "H", 0x80 if box else 0)
    # A real preceding round scan can leave the same coordinates as a direct seed.
    # Keep the target inactive so this call never publishes a contact.
    if warm:
        put(TABLE + 0x24, "H", 0)
        put(source + 0x14, "fff", seed[0] - (8 if reserved else 4), 12, seed[1])
        prepare()
        cpu.emu_start(site, site + 8, count=30000)
        require(cpu.reg_read(UC_MIPS_REG_PC) == site + 8 and reg(2) == 0, "warm-up scan")
        require(get(X, "f") + get(Z, "f") == seed, "round scan did not seed both slots")
        put(source + 0x14, "fff", 10, 12, 20)
        put(TABLE + 0x24, "H", 0x80 if box else 0)
    else:
        put(X, "f", seed[0])
        put(Z, "f", seed[1])

    if resource:
        identity, index, payload = resource
        base = 0x80150000
        script_table, attacks = struct.unpack_from(">II", payload)
        cpu.mem_write(base & 0x1FFFFFFF, payload)
        put(base, "II", base + script_table, base + attacks)
        put(0x800D1588 + identity*4, "I", base + 16)
        put(source + 4, "B", identity)
        put(source + 0xD0, "B", index)
        if identity == 96:
            # Relocate the lookup table using the game's loader helper.
            cpu.reg_write(UC_MIPS_REG_0 + 4, base + script_table)
            cpu.reg_write(UC_MIPS_REG_0 + 5, base + 16)
            cpu.reg_write(UC_MIPS_REG_0 + 31, 0x15000000)
            cpu.emu_start(0x1503D45C, 0x15000000, count=500)
            put(0x800D154C, "I", source)
            put(source + 0x232, "B", 1)
            put(source + 0xD0, "B", 0)
            put(source + 0x114, "f", 0)
            cpu.reg_write(UC_MIPS_REG_0 + 4, source)
            cpu.reg_write(UC_MIPS_REG_0 + 29, STACK - 0x1000)
            cpu.emu_start(0x1507BC14, 0x15000000, count=2000)
            require(cpu.reg_read(UC_MIPS_REG_PC) == 0x15000000, "script did not return")
            require(get(source+0xD0, "B") == (1,) and get(source+0x114, "f") == (200,),
                    "script 1 did not enable the first hit record")
            require(get(source+0x218, "I") == (base+270,) and get(source+0x21C, "H") == (20000,),
                    "script did not advance past the wait")
    put(TARGET, "I", 2)
    put(TARGET + 0x1CA, "B", 5)
    put(TARGET + 0x239, "B", group)
    put(TARGET + 0x14, "fff", 10, 14, 20)
    put(TARGET + 0xD2, "hh", 20, 20)
    cpu.ctl_flush_tb()
    writes = set()
    reads = set()

    def access(machine, kind, address, size, value, context):
        addr = address | 0x80000000
        if addr in (X, Z):
            (writes if kind == UC_MEM_WRITE else reads).add(addr)

    cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, access, begin=Z & 0x1FFFFFFF, end=X & 0x1FFFFFFF)
    prepare()
    stop = 0x1505C1E4 if resource else (EFFECT if group == 5 else site + 8)
    cpu.emu_start(site, stop, count=30000)
    require(cpu.reg_read(UC_MIPS_REG_PC) == stop, f"unexpected exit at {site:#x}")
    require(reads == {X, Z}, f"missing slot reads {reads}")
    require(writes == (set() if box else {X, Z}), f"unexpected slot writes {writes}")
    # The reserved actor's JAL delay slot stores 0.5 as its Y scale.
    x, z = seed if box else (18 if reserved else 14, 20)
    expected = (x, 16 if reserved else 14, z)
    if resource:
        expected = (x, 12 + (5 if identity == 102 else 0) * (2 if reserved else 1), z)
    require(get(POINT, "fff") == expected, f"contact point at {site:#x}")
    if resource:
        require(reg(6) == base + attacks and reg(7) == index - 1, "wrong record passed to hit handler")
        return
    if group == 5:
        require(reg(6) == 0x16 and get(reg(4), "fff") == expected, "effect position")
    else:
        require(reg(2) == 0 and reg(29) == STACK, "suppressed hit return")


def verify(path, bank):
    image = path.read_bytes()
    jal = struct.pack(">I", 0x0C000000 | ((0x1505C7D8 >> 2) & 0x3FFFFFF))
    sites = tuple(0x15000000 + off - 0x2D4B0 for off in range(0x2D4B0, 0x2275E0, 4)
                  if image[off:off+4] == jal)
    require(sites == CALLERS, "caller set changed")
    count = 0
    for site in sites:
        for box in (False, True):
            for group in (5, 30):
                for seed in ((33, 44), (-7, 44), (33, -18)):
                    for warm in (False, True):
                        probe(image, site, box, group, seed, warm)
                        count += 1
    retail = 0
    for identity, index in sorted(BOXES):
        for site in sites:
            for seed in ((33, 44), (-7, 44), (33, -18)):
                for warm in (False, True):
                    probe(image, site, True, 5, seed, warm, (identity, index, bank[identity]))
                    retail += 1
    print(f"{path}: {count} synthetic and {retail} retail record probes passed")


if __name__ == "__main__":
    bank = dict(resources())
    verify(GAME / "conker.us.bin", bank)
    verify(GAME / "build/conker.us.bin", bank)
