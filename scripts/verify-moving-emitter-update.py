"""Exercise every emitter flag combination directly and through the retail walker."""

from pathlib import Path
import struct, itertools, sys, runpy
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_BIG_ENDIAN, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here))
from verify_ido_slots import check_compiler

if not __debug__:
    raise SystemExit("Enable Python assertions")
C = here.parent / "conker"
check_compiler({"build/src/game_161520.c.o": [("func_151342BC", 1044, 19)]})
read_elf = runpy.run_path(str(here / "verify-assembly-inventory.py"))["read_elf"]
sections, _ = read_elf((C / "build/conker.us.elf").read_bytes())
rom = (C / "conker.us.bin").read_bytes()
pc = 0x151342BC
word = lambda n: struct.pack(">I", n & 0xFFFFFFFF)
sites = [
    i + 0x15000000 - 0x2D4B0
    for i in range(0x2D4B0, 0x2275E0, 4)
    if rom[i : i + 4] == word(0xC000000 | ((pc >> 2) & 0x3FFFFFF))
]

assert [i for i in range(0, len(rom), 4) if rom[i : i + 4] == word(pc)] == [0x230788]
u = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
u.mem_map(0, 0x200000)
u.mem_map(0x15000000, 0x200000)
u.mem_map(0x10000000, 0x30000)
u.mem_write(0x10000000, rom[:0x2D4B0])
u.mem_write(0x15000000, rom[0x2D4B0:0x2275E0])
u.mem_write(0x82B20, rom[0x2275E0 : 0x2275E0 + 0x2E2A0])
S = 0x801F0000
P = 0x80110000
state = P + 0x400
obj = P + 0x800
dest = P + 0xA00
pack = struct.pack
put = lambda a, b: u.mem_write(a & 0x1FFFFFFF, bytes(b))
get = lambda a, n: bytes(u.mem_read(a & 0x1FFFFFFF, n))


assert not sites and get(0x8008B4A8 + 40 * 52, 4) == word(pc)
codes = [get(pc, 1044)]
linked = sections[".game"][1]
assert linked == rom[0x2D4B0:0x2275E0]
assert sections[".game_data"][1] == rom[0x2275E0:0x255880]
codes.append(linked[pc - 0x15000000 : pc - 0x15000000 + 1044])
ri = lambda n: u.reg_read(UC_MIPS_REG_0 + n)
wr = lambda n, v: u.reg_write(UC_MIPS_REG_0 + n, v)

fl = lambda x: pack(">f", x)
bits = lambda x: int.from_bytes(fl(x), "big")


def rd(x):
    return int.from_bytes(get(x, 4), "big")


# Model release, transform, RNG, emission and expiration predicate.
helpers = [0x1516972C, 0x15143134, 0x150ADA68, 0x151348F0, 0x151AB6B8]


def hook(u, a, size, data):
    global rng
    k = helpers.index(a - 8 if a == helpers[3] + 8 else a) + 1
    trace.append(k)
    if k == 2:
        assert ri(4) == P + 36
        trace.append(ri(6) - obj)
        put(ri(5), pack(">fff", 1.0, 2.0, 3.0))
    elif k == 3:
        rng += 1
    elif k == 4:
        assert rd(ri(29) + 24) == P
        trace.extend([ri(8), ri(9), ri(6), ri(7), rd(ri(29) + 16), rd(ri(29) + 20)])
    elif k in (1, 5):
        assert ri(4) == P
    for j in (2, 3, 4, 5, 6, 7, 10, 11, 12, 13, 14, 15, 24, 25):
        wr(j, 0xABC)
    wr(2, bits((rng % 5) * 0.25) if k == 3 else m & 1)


for i, h in enumerate(helpers):
    put(
        h,
        (word(0x44086000) + word(0x44097000) if i == 3 else b"")
        + word(0x03E00008)
        + word(0x44820000 if i == 2 else 0),
    )
    u.hook_add(
        UC_HOOK_CODE,
        hook,
        begin=h + (8 if i == 3 else 0),
        end=h + (8 if i == 3 else 0),
        user_data=None,
    )
put(0x800BE9E4, word(2))
put(0x800BE9A4, fl(1.0))
put(0x80089AA0, word(helpers[-1]))
expected = []
for n, code in enumerate(codes[:2]):
    put(pc, code)
    u.ctl_remove_cache(pc, pc + 1044)
    out = []
    for flags, m in itertools.product(range(64), range(16)):
        put(P, bytes(0x700))
        put(
            P + 16,
            word(obj)
            + word(obj + 64)
            + word(0x07000000)
            + word(state)
            + word(0x02000000),
        )
        put(
            P + 48,
            fl(2)
            + fl(0.5)
            + pack(">hBBbB", 1 if m & 1 else 4, flags, 0, -1 if m & 2 else 0, 0),
        )
        put(P + 64, pack(">fffff", 4.0, 6.0, 3.0, 0.25, [0.0, 0.5, 1.0, 8.0][m % 4]))
        put(state, word(0 if m == 0 else 8 if m == 1 else 1))
        put(state + 20, pack(">fff", 1.0, 2.0, 3.0))
        put(state + 59, bytes([2 if m == 2 else 7]))
        put(state + 0x1D4, word(0 if m == 3 else obj))
        put(state + 116, bytes([15 if m == 4 else 0]))
        put(0x800BE9C0, bytes([m & 1]))
        put(0x800C35EA, bytes([m >> 2 & 1]))
        put(0x80089A70, word(0 if m == 6 else helpers[3]))
        trace = []
        rng = 0
        entry = 0x151670C0 if m >= 14 else pc
        if entry != pc:
            put(0x800DCE50, bytes(0x340))
            put(0x800DD190, bytes(32))
            put(0x800DCE50 + 0x1A0 * (m & 1) + 160, word(P))
        wr(4, P)
        wr(29, S)
        wr(31, 0x151FF000)
        for j in range(16, 24):
            wr(j, j)
        u.emu_start(entry, 0x151FF000, count=9000)
        assert (
            u.reg_read(UC_MIPS_REG_PC) == 0x151FF000
            and ri(29) == S
            and all(ri(j) == j for j in range(16, 24))
        )
        trace.extend([rd(P + 56), rd(P + 64), rd(P + 68), rd(P + 72), rd(P + 80)])
        out.append(trace)
    if n:
        assert out == expected
    else:
        expected = out
print(len(out), "cases per image, including 128 walker calls")
