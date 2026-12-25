#!/usr/bin/env python3
"""Check the round-robin actor selector and scene-view dispatch."""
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

from tools.tests import game_round_robin_slot_oracle as slots

TARGETS = {
    "build/src/game/generated_B3020.c.o": [("func_1508C9CC", 188, 8)],
    "build/src/game/generated_13D350.c.o": [("func_1510FEA0", 1068, 79)],
}


def select(text):
    def words(pc, size):
        return struct.unpack_from(f">{size}I", text, pc-0x15000000)

    code = words(0x1508C9CC, 47)
    window = words(0x1509E488, 4)
    assert window == (0x0D423273, 0, 0x10000066, 0x8FBF0014)
    seen = set()
    cases = list(slots.cases())
    for case in cases:
        for phase in (0, 8):
            memory = slots.fixture(case, phase)
            wanted, after = slots.reference(memory)
            m = slots.SlotModel(code, memory, phase).run()
            assert (m.r[2], slots.public(m.memory)) == (wanted, slots.public(after))
            assert not m.calls
            seen.update(m.visits)
    assert len(seen) == 47
    windows = 0
    for case in cases[::67] + cases[-12:]:
        for phase in (0, 8):
            memory = slots.fixture(case, phase)
            slots.put(memory, slots.STACK+phase+0x14, 0xDEAD0000, 4)
            wanted, after = slots.reference(memory)
            m = slots.SlotModel(window, memory, phase, 0x1509E488)
            m.before[29] = slots.STACK+phase+0x18
            m.code.update(zip(range(0x1508C9CC, 0x1508CA88, 4), code))
            m.code.update(zip(range(0x1509E62C, 0x1509E638, 4), words(0x1509E62C, 3)))
            m.run()
            assert m.caller_args == [()] and (m.r[2], m.memory) == (wanted, after)
            windows += 1
    return 2*len(cases), windows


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

    assert get(0x15019534, "I")[0] == 0x0D443FA8
    assert get(0x1510FEA0, "I") == (0x27BDFFB8,)
    dl, callback = 0x130000, 0x15002000
    put(0xDBFF0, "I", a)
    put(0xBE628, "I", b)
    put(0xB0DF0, "I", c)
    put(c+8, "B", 2)
    put(0x891D8+8, "I", callback)
    put(0xBE620, "II", 320, 240)
    calls = []

    def bits(*values):
        return list(struct.unpack(">"+str(len(values))+"I", struct.pack(">"+str(len(values))+"f", *values)))

    def hook(machine, pc, size, arg):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        args += list(get((machine.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFF)+16, "IIII"))
        calls.append(pc)
        value = args[0]+8
        if pc == 0x151108C4:
            assert [machine.reg_read(reg.UC_MIPS_REG_F12), machine.reg_read(reg.UC_MIPS_REG_F14)] == bits(x, y)
            assert args[2:5] == bits(z, pitch, yaw)
            value = limit
        elif pc == callback:
            assert args[1:] == bits(x, y, z, pitch, yaw, roll)+[limit]
        elif pc == 0x15110544:
            assert args[1:] == ([0, 0, 320, 240, 0, 0, 0] if clear and len(calls)==2 else [7, 6, 300, 210, 22, 28, 27])
        elif pc == 0x1501A490:
            assert args[1:6] == [view, 0, 0, 0, 0]
        machine.reg_write(reg.UC_MIPS_REG_V0, value)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for target in (0x151106A8, 0x15110544, 0x151108C4, callback, 0x1501A490):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=target, end=target)
    rows = []
    for view, angle, clear, gate, fill, limit in itertools.product(
            range(4), (-721, -180, 0, 180, 725), range(2), range(3), range(2), (0, 37)):
        calls.clear()
        x, y, z = 3+view, -5, 9
        player = a+view*0x9A0
        put(player+0x2F8, "fff", x, y, z)
        put(player+0x380, "f", angle)
        put(player+0x388, "f", angle)
        put(player+0x5EC, "f", angle)
        put(0xDCDE0+24*view+12, "fff", 0, 10, -5)
        put(b+0x180*view+0x24, "ffff", 6, 210, 7, 301)
        put(0x82FA4, "I", view)
        put(0xBE635, "B", clear)
        put(0xC35EA, "B", gate)
        put(0xC3681, "BB", 1, fill)
        cpu.mem_write(0xD9B68, b"\xA5"*32)
        cpu.mem_write(dl, b"\xCC"*80)
        pitch, yaw, roll = (180-angle)%360-180, (-angle-10)%360, (angle+175)%360-180
        result = run(0x1510FEA0, dl, 1)
        expected = [0x151106A8]+[0x15110544]*clear
        if gate != 1:
            expected += [0x15110544] if fill else [0x151108C4]+[callback]*bool(limit)+[0x1501A490]
        assert calls == expected
        assert bytes(cpu.mem_read(0xD9B68, 32)) == (bytes(12)+b"\xA5"*4)*2
        assert result == dl + 8*(2+len(expected))
        rows.append((view, angle, clear, gate, fill, limit, result-dl, *get(dl, "20I")))
    return rows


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
    rows = exercise(*reference)
    assert len(rows) == 480 and rows == exercise(*linked)
    counts = select(reference[0])
    assert counts == select(linked[0]) == (6064, 116)
    print(counts, "slot and caller checks, 480 view cases per image")
