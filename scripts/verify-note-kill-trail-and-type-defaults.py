#!/usr/bin/env python3
"""Check note-end removal, trail history and actor defaults."""
from pathlib import Path
import runpy
import itertools
import subprocess
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler

TARGETS = {
    "build/src/game/generated_1E37D0.c.o": [("func_151B77F4", 420, 5)],
    "build/src/init_1AAE0.c.o": [("func_1001ADA4", 388, 0)],
    "build/src/game/generated_14D110.c.o": [("func_151216F8", 460, 4)],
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

    sys.path.insert(0, str(HERE.parent))
    from tools.tests import game_trail_record_update_151b77f4_guest as trail
    from tools.tests import game_type_parameter_defaults_151216f8_guest as defaults

    words = struct.unpack_from(">105I", text, 0x1B77F4)
    cases = trail.cases()
    for case in cases:
        trail.check(words, case)
    words = struct.unpack_from(">115I", text, 0x1216F8)
    actors = defaults.corpus()
    for case in actors:
        initial = defaults.fixture(case)
        wanted = defaults.reference(initial, case)
        m = defaults.Oracle(words, case, initial).run()
        assert defaults.public(m.memory) == defaults.public(wanted)
        assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
        assert m.f[20:] == m.before_f[20:] and not m.calls

    count = 0
    free, alloc = a + 0x48, a + 0x50
    for size in range(5):
        for match, offset, old in itertools.product(range(size+1), (-1, 0, 1), (0, b+512)):
            nodes = [b+i*64 for i in range(size)]
            links = {free: [old, 0], alloc: [b if size else 0, 0]}
            if old:
                links[old] = [0, free]
            for i, node in enumerate(nodes):
                links[node] = [nodes[i+1] if i+1 < size else 0,
                               nodes[i-1] if i else alloc, i+1]
                put(node+12, "hHI", 5 if i == match or i%2 else 4, 0,
                    c if i == match or not i%2 else c+64)
            for addr, values in links.items():
                put(addr, "I"*len(values), *values)
            deadline = (match+1)*(match+2)//2 + offset
            result = run(0x1001ADA4, a, c, deadline)
            assert result == int(match == size or offset < 0), (size, match, offset, result)
            if match < size and offset < 0:
                node = nodes[match]
                nxt, prev, delta = links[node]
                if nxt:
                    links[nxt][1] = prev
                    links[nxt][2] += delta
                links[prev][0] = nxt
                if old:
                    links[old][1] = node
                links[node][:2] = [old, free]
                links[free][0] = node
            for addr, values in links.items():
                assert get(addr, "I"*len(values)) == tuple(values), (size, match, offset, addr)
            count += 1
    print(len(cases), "trail,", len(actors), "actor,", count, "note-end cases")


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
    print("317 words, 9 relocations")
