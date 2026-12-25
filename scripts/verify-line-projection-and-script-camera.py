#!/usr/bin/env python3
"""Check projection and script camera behavior on retail and linked images."""
from pathlib import Path
import runpy
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game_16EE20.c.o": [("func_1514563C", 260, 0)],
    "build/src/game/generated_EBD00.c.o": [("func_150BE850", 348, 17)],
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

    origin = (1, 2, 3)
    for pc in (0x1514563C, 0x15145548):
        for direction, point, factor in [
                ((0, 0, 0), (3, 4, 5), None), ((2, 0, 0), (-1, 9, 6), -1),
                ((2, 0, 0), (2, 9, 6), .5), ((0, 0, -2), (8, 9, -1), 2),
                ((2, 2, 0), (2, 4, 8), .75)]:
            for out in (a, b, c, a+64):
                for pointer in (0, a+128):
                    put(a, "3f", *origin)
                    put(b, "3f", *direction)
                    put(c, "3f", *point)
                    put(a+64, "3f", 9, 9, 9)
                    before = get(out, "3f")
                    put(a+128, "f", 55)
                    put(0x180010, "I", pointer)
                    result = run(pc, a, b, c, out)
                    if pc == 0x1514563C:
                        assert result == int(factor is not None)
                    assert get(a+128, "f") == (factor if pointer and factor is not None else 55,)
                    expected = before if factor is None else tuple(
                        x+factor*y for x, y in zip(origin, direction))
                    # The segment wrapper reads its inputs again after the projection writes.
                    if pc == 0x15145548:
                        start = expected if out == a else origin
                        vector = expected if out == b else direction
                        if factor is None or factor < 0:
                            expected = start
                        elif factor > 1:
                            expected = tuple(x+y for x, y in zip(start, vector))
                    assert get(out, "3f") == expected, (pc, out, factor, get(out, "3f"), expected)

    query, send, prepare, enter, select, update, leave = (
        0x1509BE40, 0x1509BFB0, 0x1512868C, 0x15123934, 0x151254F4, 0x15123070, 0x151239CC)
    calls = []

    def callback(uc, pc, size, _):
        args = tuple(uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        result = 0
        if pc == query:
            i = len(calls)
            assert args[:3] == (0, (0x2006, 0x2005, 0x2000)[i], (0xB7, 0xBC, 0xBB)[i])
            result = (5, condition, value)[i]
        elif pc == send:
            assert args[:3] == (0, 0x400E, int(active))
        else:
            assert args[0] == a
            if pc == enter:
                assert args[1:] == (8, 0, 123) and get(0x180000-48+16, "I") == (3,)
                result = success
            elif pc == leave:
                assert args[1] == 3
                result = success
            elif pc == select:
                assert args[1] == (4 if active else 0)
        calls.append(pc)
        uc.reg_write(reg.UC_MIPS_REG_V0, result & 0xFFFFFFFF)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (query, send, prepare, enter, select, update, leave):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    assert get(0x896B8, "I") == (0x150BE850,)
    put(0xCC335, "B", 5)
    for condition in (0, 1):
        for value in (-1, 0):
            active = bool(condition and value != -1)
            for mode in (2, 8):
                for success in (0, 1):
                    calls.clear()
                    put(a+0x2C, "I", mode)
                    put(a+0x134, "I", 123)
                    put(a+0x84, "I", 12)
                    put(a+0x73C, "H", 77)
                    for off in (0x190, 0x348, 0x34C, 0x374, 0x674):
                        put(a+off, "f", 9)
                    run(0x150BE850, a)
                    if active:
                        tail = [send]+[prepare]*(mode != 8)+[enter]+[select]*success+[update]
                    else:
                        tail = [leave]+[select, send]*success
                    assert calls == [query]*3+tail
                    assert get(a+0x84, "I") == (0x1000208 if success and active else 12,)
                    assert get(a+0x73C, "H") == (0 if success and active else 77,)
                    assert get(a+0x674, "f") == (0 if success else 9,)
                    assert get(a+0x348, "ff") == ((575, 575) if active else (9, 9))
                    assert get(a+0x374, "f") == (778 if active else 9,)
                    assert get(a+0x190, "f") == (0 if active else 9,)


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
    print("152 raw words, 17 relocations, 96 guest cases per image")
