#!/usr/bin/env python3
"""Exercise audio and record callbacks in retail and production images."""
from pathlib import Path
import runpy
import itertools
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_5D2C0.c.o": [("func_15033BDC", 548, 6)],
    "build/src/game_18D770.c.o": [("func_15161F4C", 232, 3)],
    "build/src/game_1897A0.c.o": [("func_1515CF9C", 148, 0)],
    "build/src/game/generated_CBAF0.c.o": [("func_1509E640", 176, 8)],
    "build/src/game/generated_F4B20.c.o": [("func_150C7670", 204, 2)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a, b, c = 0x100000, 0x110000, 0x120000
    stack, stop = 0x80180000, 0x15001000

    def put(addr, fmt, *args):
        cpu.mem_write(addr, struct.pack(">" + fmt, *args))

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))

    def run(pc, *args):
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.emu_start(pc, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    select, release = 0x151FF000, 0x1516972C
    start, level, stop_music = 0x1001263C, 0x151F2D6C, 0x151F2BA8
    rng, play, create, cancel = 0x150ADA20, 0x10010FFC, 0x1000FA64, 0x100111C8

    def capture(cpu, pc, size, argc):
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(min(argc, 4)))
        if argc > 4:
            sp = cpu.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF
            args += get(sp+16, str(argc-4)+"I")
        calls.append((pc, *args))
        cpu.reg_write(reg.UC_MIPS_REG_V0, 2 if pc == rng else 123)

    for pc, argc in ((select, 3), (release, 1), (start, 3), (level, 2), (stop_music, 0),
                     (rng, 0), (play, 6), (create, 12), (cancel, 1)):
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, capture, argc, pc, pc)

    def callback(offset, expected):
        address = get(0x82B20 + offset - 0x2275E0, "I")[0]
        assert address == expected
        return address

    sequence = callback(0x22CFA8, 0x1509E640)
    put(a+8, "II", 45, 78)
    for state, command in itertools.product((-1, 0, 2, 3, 4, 5), range(-1, 4)):
        calls = []
        put(0xD3840, "i", state)
        assert run(sequence, 7, command, a) == int(0 <= command <= 2)
        assert calls == {0: [(start, 7, 45 if state >= 3 else 32767, 64)],
                         1: [(level, 45, 78 if state == 4 else 0)], 2: [(stop_music,)]}.get(command, [])

    scale = callback(0x22E3EC, 0x150C7670)
    put(a+0x170, "I", b)
    put(b+0x14, "I", c)
    factor = get(0xA04C0, "f")[0]
    for value in range(256):
        put(c+47, "B", value)
        assert run(scale, a) == 1
        assert get(a+112, "B") == (int(value*factor) & 255,)

    record = callback(0x22FB44, 0x1515CF9C)
    put(a+0x94, "I", c)
    put(a+16, "3i", -7, 8, 9)
    put(b+8, "f", -2.5)
    for capacity in range(1, 12):
        for used, cursor in itertools.product(range(-1, capacity+1), range(capacity)):
            put(a+37, "B", capacity)
            put(a+44, "b", used)
            put(a+46, "B", cursor)
            put(b+57, "b", 0)
            expected = bytearray(16*capacity)
            cpu.mem_write(c, bytes(expected))
            assert run(record, a, b) == 1
            full = used >= capacity-1
            if not full:
                struct.pack_into(">3if", expected, 16*cursor, -7, 8, 9, -2.5)
            assert get(a+44, "b") == (used + int(not full),)
            assert get(a+46, "B") == ((cursor+int(not full)) % capacity,)
            assert get(b+57, "b") == (-int(full),)
            assert cpu.mem_read(c, len(expected)) == expected

    reference = callback(0x22FC64, 0x15161F4C)
    for mode, ref, uid, active in itertools.product((0, 1, 45, 255), (1, 2, 3), (5, 6), (0, 1)):
        calls = []
        put(a+24, "IBB", ref, uid, 3)
        put(b, "IIBB", 1, 2, 8, 9)
        if mode == 0:
            put(b+4, "B", 5)
        put(0x8B364, "I", select if active else 0)
        run(reference, a, b, mode)
        removed = mode == 0 and (ref == 1 or uid == 5)
        assert calls == [(release, a)]*removed + [(select, a, b, mode)]*active
        want = (3-ref, 10-ref) if mode == 45 and ref < 3 else (ref, uid)
        assert get(a+24, "IB") == want

    state, volume, sound = c+0x400, c+0x800, c+0x804
    for valid, kind, vol, old, ticks, anim in itertools.product(
            range(4), (0, 55), (0, 1), (0x15F, 0x513), (119, 120), (1, 0x15F)):
        calls = []
        put(a+24, "II", b if valid else 0, c if valid != 1 else 0)
        put(a+2, "3h", 0, 0, 0)
        put(a+36, "H", 7)
        put(b+1, "B", kind)
        put(b+56, "II", old, 0)
        put(c, "I", valid != 2)
        put(c+20, "3f", 12.75, -7.25, 4.0)
        put(c+132, "H", anim)
        put(c+0x31C, "I", state)
        put(state+0x19C, "H", ticks)
        put(volume, "IH", vol, 44)
        put(0x180010, "III", 0, 0, sound)
        status = run(0x15033BDC, a, 0, volume, 0)
        want, result, cached, handle = [], 1, old, 0
        if valid == 3:
            if kind == 55:
                result = 0
                if not vol:
                    want = [(cancel, 7)]
                else:
                    cached = anim
                    if old != anim and anim == 0x15F:
                        want = [(rng,), (play, 0, 0x446, 24000, 0, 0, c)]
            elif vol:
                result = int(ticks < 120 and old == 0x513)
                if result:
                    cached, handle = 0x3A1, 123
                    want = [(create, cached, 12, 0xFFFFFFF9, 4, 32000, 1000, 500,
                             0x15033BDC, b, c, 0, 0)]
        assert calls == want and result == status, (calls, want, status, result)
        assert get(b+56, "II") == (cached, handle)
        assert get(a+2, "3h") == ((12, -7, 4) if valid == 3 else (0, 0, 0))
        assert get(sound, "H") == ((0 if want == [(cancel, 7)] else 44),)
        assert get(a+36, "H") == ((0 if want == [(cancel, 7)] else 7),)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880], retail[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("327 words, 19 relocations, 1100 calls per image")
