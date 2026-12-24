"""Exercise the shared actor triangle-bounds frame in the linked US game."""
import itertools
from pathlib import Path
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

ENTRY, RESTORE, CLEANUP, END = 0x150A4B04, 0x150A4EF4, 0x150A4F5C, 0x150A4FA0
ALLOC, FREE = 0x10003C40, 0x10004074
ACTOR, MATRIX, GROUPS, VERTICES, FACES = 0x800CC2D0, 0x80100000, 0x80100100, 0x80100200, 0x80100300
BUFFERS = (0x80101000, 0x80101100, 0x80101200)
SIZES = (48, 8, 4)
STACK, RETURN = 0x80103800, 0x150A5000
SAVED = (*range(16, 24), 30, 28)
POINTS = ((-3, 4, 5), (6, -7, 8), (1, 2, -9))


def exercise(code, gate, present, fail=None, order=(0, 1, 2)):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x110000)
    cpu.mem_map(ENTRY & ~4095, 8192)
    cpu.mem_map(0x10003000, 8192)
    cpu.mem_write(ENTRY, code)

    def put(address, fmt, *values):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">" + fmt, *values))

    def read(address, count):
        return bytes(cpu.mem_read(address & 0x1FFFFFFF, count))

    def reg(i):
        return cpu.reg_read(UC_MIPS_REG_0 + i)

    def slots():
        return struct.unpack(">3I", read(ACTOR + 0x264, 12))

    # Load and inspect individual odd/even single registers in the guest's FR=0 mode.
    floats = struct.pack(">12I", *(0x3F100000+i for i in range(12)))
    cpu.mem_write(STACK & 0x1FFFFFFF, floats)
    before = ENTRY - 48
    for i in range(12):
        cpu.mem_write(before + 4*i, struct.pack(">I", 0xC7B40000 + (i << 16) + 4*i))
        cpu.mem_write(RETURN + 4*i, struct.pack(">I", 0xE7B40040 + (i << 16) + 4*i))
    for i in SAVED:
        cpu.reg_write(UC_MIPS_REG_0 + i, 0xB0000000 + i)
    for i, value in [(4, ACTOR), (29, STACK), (31, RETURN)]:
        cpu.reg_write(UC_MIPS_REG_0 + i, value)

    put(ACTOR, "IB", int(gate != "inactive"), 2)
    put(ACTOR + 0xF8, "I", 0 if gate == "disabled" else 0x4000)
    put(ACTOR + 0x1D4, "I", 0 if gate == "matrix" else MATRIX)
    put(ACTOR + 0x270, "f", 5)
    # Last of 25 actors is on the radius in XZ despite a large Y offset.
    neighbor = ACTOR + 24*0x32C
    put(neighbor, "I", int(gate != "alone"))
    put(neighbor + 0x14, "3f", 3, 900, 5 if gate == "far" else 4)
    put(0x800C5C08 + 8, "I", 0 if gate == "groups" else GROUPS)
    for addr, value in [(0x800C5EF8, 2), (0x800C57A0, 3), (0x800C5918, 1)]:
        put(addr + 4, "H", value)
    put(0x800C6070 + 8, "I", FACES)
    put(GROUPS, "6I", 0, 0, 0, VERTICES, 3, 1)
    put(MATRIX + 64, "16f", 0, 1, 0, 0, -1, 0, 0, 0, 0, 0, 2, 0, 10, -5, 3, 1)
    for i, point in enumerate(POINTS):
        put(VERTICES + 16*i, "3h", *point)
    put(FACES, "3I", *(16*i for i in order))
    initial = [p if present & (1 << i) else 0 for i, p in enumerate(BUFFERS)]
    put(ACTOR + 0x264, "3I", *initial)
    for address, size in zip(BUFFERS, SIZES):
        put(address, f"{size+4}s", b"\x55"*(size+4))

    calls, trace = [], []

    def hook(machine, pc, width, data):
        trace.append(pc)
        if pc in (RESTORE, CLEANUP, ALLOC, FREE):
            assert reg(29) == STACK - 112
        if pc == CLEANUP:
            assert reg(16) == ACTOR
        if pc == RESTORE:
            assert read(STACK - 112 + 0x38, 48) == floats
        if pc == ALLOC:
            i = SIZES.index(reg(4))
            assert [reg(j) for j in (5, 6, 7)] == [1, 1, 2]
            calls.append(("alloc", i))
            result = 0 if i == fail else BUFFERS[i]
        elif pc == FREE:
            i = BUFFERS.index(reg(4))
            assert slots()[i] == 0
            calls.append(("free", i))
            result = 0
        else:
            return
        for i in (*range(2, 16), 24, 25):
            machine.reg_write(UC_MIPS_REG_0 + i, 0xCCCC0000 + i)
        machine.reg_write(UC_MIPS_REG_0 + 2, result)
        machine.reg_write(UC_MIPS_REG_PC, reg(31))

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(before, RETURN + 48, count=1800)
    assert trace[-12:] == list(range(RETURN, RETURN + 48, 4))
    assert reg(29) == STACK and reg(31) == RETURN
    assert all(reg(i) == 0xB0000000 + i for i in SAVED)
    assert read(STACK + 64, 48) == floats
    expected = []
    if gate == "near":
        for i in range(3):
            if not initial[i]:
                expected.append(("alloc", i))
                if fail == i:
                    break
                initial[i] = BUFFERS[i]
    cleanup = gate != "near" or fail is not None
    if cleanup:
        expected.extend(("free", i) for i, p in enumerate(initial) if p)
    assert calls == expected and slots() == ((0, 0, 0) if cleanup else BUFFERS)
    assert trace.count(CLEANUP) == int(cleanup) and trace.count(RESTORE) == 1
    output = [bytearray(b"\x55"*(size+4)) for size in SIZES]
    if not cleanup:
        points = [(10-y, x-5, 2*z+3) for x, y, z in POINTS]
        for i, point in enumerate(points):
            struct.pack_into(">3h", output[0], 16*i, *point)
        x, y, z = zip(*points)
        struct.pack_into(">4h", output[1], 0, min(x), min(z), max(x), max(z))
        struct.pack_into(">2h", output[2], 0, min(y), max(y))
    for addr, data in zip(BUFFERS, output):
        assert read(addr, len(data)) == data
    return {pc for pc in trace if ENTRY <= pc < END}


def main():
    game = ROOT / "conker"
    elf = (game / "build/conker.us.elf").read_bytes()
    rom = (game / "conker.us.bin").read_bytes()
    size = END - ENTRY
    off = elf_slot_offset(elf, ENTRY, size)
    code = elf[off:off+size]
    assert code == rom[0xD1FB4:0xD1FB4+size]
    caller = elf_slot_offset(elf, 0x1502BEAC, 4)
    assert elf[caller:caller+4] == struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    cases = []
    for mask in range(8):
        for gate in ("inactive", "matrix", "disabled", "groups", "alone", "far"):
            cases.append((gate, mask))
        for i in range(3):
            if not mask & (1 << i):
                cases.append(("near", mask, i))
        for order in itertools.permutations(range(3)):
            cases.append(("near", mask, None, order))
    visited = set()
    for case in cases:
        visited.update(exercise(code, *case))
    assert visited == set(range(ENTRY, END, 4)), sorted(set(range(ENTRY, END, 4)) - visited)
    # Remove one instruction at a time in a private copy, never the reference.
    mutations = [
        (RESTORE, "inactive", 0),       # leave s0 holding the actor
        (0x150A4F48, "near", 0),       # leave the vertex pointer in f31
        (0x150A4F64, "disabled", 7),   # free without clearing the first pointer
        (0x150A4ED8, "near", 7),       # omit the upper Z bound
        (0x150A4EE0, "near", 7),       # omit the lower Y bound
    ]
    for pc, gate, mask in mutations:
        offset = pc - ENTRY
        changed = code[:offset] + bytes(4) + code[offset+4:]
        try:
            exercise(changed, gate, mask)
        except AssertionError:
            continue
        raise AssertionError(f"Undetected mutation at {pc:#x}")
    print(len(mutations), "mutations rejected")
    print(len(cases), "cases passed,", len(visited), "words covered")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
