#!/usr/bin/env python3
"""Check pointer loops, effect lookup, view records and decimal drawing."""
from pathlib import Path
import runpy
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

from tools.tests import game_view_record_list_150a104c_oracle as view
from tools.tests import test_game_decimal_display as decimal

TARGETS = {
    "build/src/game_1944C0.c.o": [("func_1516706C", 84, 4)],
    "build/src/game/generated_E4070.c.o": [("func_150B6D78", 132, 10)],
    "build/src/game/generated_CDE80.c.o": [("func_150A104C", 376, 3)],
    "build/src/game/generated_1D2B10.c.o": [("func_151A6BD8", 184, 4)],
    "build/src/game/generated_215960.c.o": [("func_151EADFC", 624, 6)],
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

    def capture(cpu, pc, size, data):
        if pc == release:
            calls.append(cpu.reg_read(reg.UC_MIPS_REG_A0))
        else:
            calls.append(pc)
            if pc == callbacks[0] and replace:
                put(0x8CB68, "I", callbacks[2])

    release = 0x1516972C
    callbacks = [0x151FF000 + i*16 for i in range(3)]
    for pc in [release, *callbacks]:
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, capture, None, pc, pc)
    for mask in range(8):
        for replace in (False, True):
            calls = []
            slots = [p if mask >> i & 1 else 0 for i, p in enumerate(callbacks)]
            put(0x8CB64, "3I", *slots)
            run(0x1516706C)
            if replace and slots[0]:
                slots[1] = callbacks[2]
            assert calls == list(filter(None, slots))

    for mask in range(2048):
        calls = []
        slots = [a+4*i if mask >> i & 1 else 0 for i in range(11)]
        put(0xD9890, "13I", 0xAABBCCDD, *slots, 0x12345678)
        run(0x150B6D78)
        assert calls == list(filter(None, slots))
        assert get(0xD9890, "13I") == (0x03BBCCDD, *([0]*11), 0x12345678)

    put(0xA5770, "2I", 103, 2)
    for mask in range(256):
        first = 0
        for i in range(8):
            node = b+64*i
            if i % 2 == 0:
                row = i//2 % 2
                put(0xDCE50+4*(row*104+(103 if i < 4 else 2)), "I", node)
            put(node+8, "I", node+64 if i % 2 == 0 else 0)
            match = mask >> i & 1
            put(node+0x13, "B", 44 if match or i % 2 else 43)
            put(node+40, "I", a if match or not i % 2 else c)
            if match and not first:
                first = node
        assert run(0x151A6BD8, a) == first

    words = struct.unpack_from(">94I", text, 0xA104C)
    for case in view.cases():
        initial = view.fixture(case)
        expected = view.reference(initial, case)
        machine = view.Oracle(words, initial, case)
        machine.run()
        assert (view.observable(machine.memory, case), machine.calls, machine.query_observations) == expected[:3]
        for offset in view.FIELDS:
            addr = view.query(case)+offset
            assert view.rd(machine.memory, addr) == view.rd(expected[3], addr)

    digits = struct.unpack_from(">156I", text, 0x1EADFC)
    tables = data[0x90074-0x82B20:0x900B8-0x82B20]
    for args in decimal.CASES:
        vm = decimal.DecimalGuest([0., 0., 0.])
        assert vm.simulate(digits, tables, *args) == decimal.expected(*args)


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
    subprocess.run([sys.executable, "-B", "-m", "unittest", "tools.tests.test_game_decimal_display"],
                   cwd=GAME.parent, check=True)
    print("350 words, 27 relocations, 2320 loop cases,", len(list(view.cases())), "views,", len(decimal.CASES), "digits")
