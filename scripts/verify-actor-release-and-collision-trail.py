#!/usr/bin/env python3
"""Verify actor cleanup callbacks and collision trail construction against both game images."""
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
    "build/src/game_83300.c.o": [("func_15060F28", 704, 39)],
    "build/src/game/generated_133190.c.o": [("func_15107700", 484, 5)],
}


def exercise(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    a = 0x100000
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

    import hashlib
    from tools.tests import game_burst_factory_15107700_models as trail

    import tempfile
    from unittest.mock import patch

    with tempfile.TemporaryDirectory() as tmp, patch.object(trail.fp.p, "O", Path(tmp)):
        trail.fp.prepare()
    words = struct.unpack_from(">121I", text, 0x107700)
    covered = set()
    for count, case in enumerate(trail.corpus(), 1):
        result = trail.Machine(words, case).run()
        result.verify()
        covered.update(result.visits)
    assert covered == set(range(0x15107700, 0x151078E4, 4)) - {0x15107744, 0x15107870}

    # Match the complete little-endian transcript in test_game_actor_release.py.
    actor = 0x800CC2D0 + 812*3
    base = actor & 0x1FFFFFFF
    cpu.mem_map(0x400000, 0x50000)
    slots = 0x110000
    put(0xD210C, "I", slots)
    log = bytearray()

    def event(pc, first, second, third):
        log.extend(struct.pack("<7I", pc, first, second, third, get(a+2, "B")[0],
                               get(slots+7, "B")[0], get(base+0x31C, "I")[0]))

    def helper(machine, address, size, unused):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(3)]
        arity = services[address]
        event(address, *(args[:arity] + [0]*(3-arity)))
        if address == 0x15188AD0 and k & 64:
            put(base+0x31C, "I", 0x440000)

    services = dict.fromkeys((0x1514D310, 0x15084558, 0x10004074, 0x1516972C,
                              0x10010AA8, 0x150303E4, 0x15060D54, 0x1505F188,
                              0x15188AD0, 0x1503E260), 1)
    services.update({0x1504AF10: 3, 0x151695F0: 2, 0x150626EC: 2, 0x100043B4: 2})
    for pc in services:
        put(pc, "II", 0x03E00008, 0)
        cpu.hook_add(UC_HOOK_CODE, helper, begin=pc, end=pc)
    offsets = (608, 612, 616, 620, 472, 724, 772, 776, 780, 784, 788, 720, 804)
    for reason, kind, k in itertools.product((0, 1, 2, 5), (1, 2, 3), range(128)):
        put(base+5, "B", kind)
        put(base+0x13F, "B", 255 if k & 1 else 7)
        put(base+0x144, "I", 0 if k & 2 else a)
        put(a, "HB", (0, 1, 32, 33)[(k>>2)&3], 0)
        put(slots+7, "B", 219)
        put(0x82FA0, "i", (-1, 0, 1, 3)[k>>5])
        put(base+0x31C, "I", 0x410000 if k & 16 else 0)
        put(0x41011C, "I", 0x500000 if k & 32 else 0)
        for i, off in enumerate(offsets):
            put(base+off, "I", 0x600000+off if k & (1 << (i%7)) else 0)
        run(0x15060F28, actor, reason)
        event(0, 0, 0, 0)
    assert len(log) == 695296, len(log)
    assert hashlib.sha256(log).hexdigest() == "b476e409e6b50dd4ce56f22105a8716d8be37e9b404f3fd0e538e79d9d7c9302"
    print("1536 actor releases and", count, "trail cases")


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
    print("297 words and 44 relocations")
