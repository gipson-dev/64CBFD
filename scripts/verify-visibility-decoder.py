"""Exercise the visibility row decoder and its frame-sharing prefix-tree builder in the linked US game."""
import itertools
from pathlib import Path
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

ENTRY, BUILDER, END = 0x150183D0, 0x15018500, 0x150186D0
ALLOC, RETURN = 0x10003C40, 0x15018700
STREAM, BOOK, NODES, ROWS, STACK = 0x80100000, 0x80101000, 0x80102000, 0x80103000, 0x80104800


def exercise(code, codes, width, phase):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0xBE000, 4096)
    cpu.mem_map(0x100000, 0x5000)
    cpu.mem_map(ENTRY & ~4095, 4096)
    cpu.mem_map(ALLOC & ~4095, 4096)
    cpu.mem_write(ENTRY, code)

    def put(address, data):
        cpu.mem_write(address & 0x1FFFFFFF, data)

    def read(address, count):
        return bytes(cpu.mem_read(address & 0x1FFFFFFF, count))

    def reg(i):
        return cpu.reg_read(UC_MIPS_REG_0 + i)

    capacity = 6 * (2 * len(codes) - 1)
    book = bytearray(4 + 256*8)
    struct.pack_into(">I", book, 0, capacity)
    for symbol, bits in codes.items():
        struct.pack_into(">II", book, 4 + symbol*8, int(bits, 2), len(bits))
    put(BOOK, bytes(book))
    height = 9
    # Derive expected cursor pairs from the known messages, without walking the tree.
    stream = ""
    cursors = bytearray()
    for row in range(height):
        cursors.extend(struct.pack(">hh", (len(stream)-1)//8, -len(stream) % 8))
        for x in range(width):
            stream += list(codes.values())[(x + 3*row + phase) % len(codes)]
    padded = stream + "0" * (-len(stream) % 8)
    put(STREAM, int(padded, 2).to_bytes(len(padded)//8, "big"))
    put(NODES, b"\xCC" * (capacity+8))
    put(ROWS, b"\xCC" * (4*height+8))
    args = (width, height, STREAM, BOOK)
    for i, value in enumerate(args, 4):
        cpu.reg_write(UC_MIPS_REG_0+i, value)
    for i in range(16, 24):
        cpu.reg_write(UC_MIPS_REG_0+i, 0x44000000+i)
    cpu.reg_write(UC_MIPS_REG_0+29, STACK)
    cpu.reg_write(UC_MIPS_REG_0+31, RETURN)
    put(STACK+16, struct.pack(">I", phase))
    visits, allocations = [], []

    def hook(machine, pc, size, data):
        visits.append(pc)
        if pc in (BUILDER, ALLOC, END-16, ENTRY+64):
            assert reg(29) == STACK-56
            assert read(STACK, 16) == struct.pack(">4I", *args)
        if pc == END-16:
            assert reg(20) == ENTRY+64  # jr s4 after the nested allocator call
        if pc != ALLOC:
            return
        assert [reg(i) for i in (5, 6, 7)] == [1, 0, 0]
        allocations.append(reg(4))
        for i in (*range(2, 16), 24, 25):
            machine.reg_write(UC_MIPS_REG_0+i, 0xCCCC0000+i)
        machine.reg_write(UC_MIPS_REG_0+2, NODES if len(allocations) == 1 else ROWS)
        machine.reg_write(UC_MIPS_REG_PC, reg(31))

    cpu.hook_add(UC_HOOK_CODE, hook)
    cpu.emu_start(ENTRY, RETURN, count=50000)
    assert visits[-2:] == [BUILDER-8, BUILDER-4]
    assert visits.count(END-16) == visits.count(ENTRY+64) == 1
    assert allocations == [capacity, 4*height]
    assert reg(29) == STACK and reg(31) == RETURN
    assert all(reg(i) == 0x44000000+i for i in range(16, 24))
    assert read(0x800BE5D0, 12) == struct.pack(">3I", STREAM, ROWS, NODES)
    assert read(ROWS, len(cursors)+8) == cursors + b"\xCC"*8
    assert read(NODES+capacity, 8) == b"\xCC"*8
    used = set()
    for symbol, bits in codes.items():
        offset = 0
        for bit in bits:
            used.add(offset)
            tag, left, right = struct.unpack(">hHH", read(NODES+offset, 6))
            assert tag == -1
            offset = right if bit == "1" else left
            assert 0 < offset < capacity and offset % 6 == 0
        used.add(offset)
        assert read(NODES+offset, 6) == struct.pack(">HHH", symbol, 0, 0)
    assert len(used)*6 == capacity
    return {pc for pc in visits if ENTRY <= pc < END}


def main():
    game = ROOT / "conker"
    elf = (game / "build/conker.us.elf").read_bytes()
    rom = (game / "conker.us.bin").read_bytes()
    size = END - ENTRY
    off = elf_slot_offset(elf, ENTRY, size)
    code = elf[off:off+size]
    assert code == rom[0x45880:0x45880+size]
    assert code[-8:] == bytes(8)  # alignment following jr s4 and its delay slot
    for call, dest in [(0x150026A4, ENTRY), (0x15018408, BUILDER)]:
        pos = elf_slot_offset(elf, call, 4)
        assert elf[pos:pos+4] == struct.pack(">I", 0x0C000000 | ((dest >> 2) & 0x3FFFFFF))
    visited = set()
    count = 0
    for bits in [("0", "10", "110", "111"), ("00", "01", "10", "11")]:
        for order in itertools.permutations(bits):
            codes = dict(zip((0, 5, 127, 255), order))
            for width in (1, 16, 32):
                visited.update(exercise(code, codes, width, count))
                count += 1
    # Deep shared prefixes exercise both directions of node splitting and reuse.
    for order in (range(8), reversed(range(8)), (0, 7, 3, 4, 2, 5, 6, 1)):
        codes = {i: format(v, "03b") for i, v in enumerate(order)}
        visited.update(exercise(code, codes, 16, count))
        count += 1
    assert visited == set(range(ENTRY, END-8, 4)), sorted(set(range(ENTRY, END-8, 4)) - visited)
    print(count, "cases passed,", len(visited), "words covered")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
