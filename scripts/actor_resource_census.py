"""Read the private US assets0F bank and check actor resource layout in memory."""
from collections import Counter
import hashlib
from pathlib import Path
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_PC

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.asset_dump import get_us_sections, read_table, unrzip

BOXES = {(21, 1), (21, 2), (21, 3), (43, 1), (96, 1), (102, 1)}


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def resources():
    rom = (ROOT / "baserom.us.z64").read_bytes()
    require(hashlib.sha1(rom).hexdigest() == "4cbadd3c4e0729dec46af64ad018050eada4f47a",
            "Expected the original US ROM")
    start, end = get_us_sections(rom)[0]["assets0F"]
    bank = rom[start:end]
    rows = read_table(bank)
    require(len(rows) == 187, "actor directory size")
    for identity, (offset, kind, last, size) in enumerate(rows):
        require(last == (identity == len(rows)-1), "actor directory terminator")
        if size:
            require(kind == 1 and offset + size <= len(bank), identity)
            yield identity, unrzip(bank[offset:offset+size])


def check_lookup(cpu, identity, data, table, entries):
    # Execute the relocation loop and each named lookup with a freshly loaded resource.
    base, actor, stop = 0x80150000, 0x80110000, 0x15000000

    def word(address, value):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">I", value))

    def call(entry, a0, a1):
        for index, value in [(4, a0), (5, a1), (29, 0x801F0000), (31, stop)]:
            cpu.reg_write(UC_MIPS_REG_0 + index, value)
        cpu.emu_start(entry, stop, count=5000)
        require(cpu.reg_read(UC_MIPS_REG_PC) == stop, (identity, entry, a1))
        return cpu.reg_read(UC_MIPS_REG_0 + 2)

    cpu.mem_write(base & 0x1FFFFFFF, data)
    word(base, base + table)
    word(0x800D1588 + 4*identity, base + 16)
    word(0x800D154C, actor)
    cpu.mem_write((actor & 0x1FFFFFFF) + 4, bytes([identity]))
    call(0x1503D45C, base + table, base + 16)
    for script_id, offset in entries.items():
        require(call(0x1507BB28, 0, script_id) == base + offset, (identity, script_id))


def dispatch(cpu, pc, command):
    # Replay the loop's operand fetch and indirect call at this candidate boundary.
    # Stop before the handler changes any state or runs another script.
    cpu.mem_write(0x110218, struct.pack(">I", 0x80150000 + pc))
    cpu.mem_write(0xD1890, bytes(b ^ 255 for b in command[1:]))
    cpu.reg_write(UC_MIPS_REG_0 + 16, 0x80110000)
    cpu.reg_write(UC_MIPS_REG_0 + 29, 0x801F0000)
    target, = struct.unpack(">I", cpu.mem_read(0x86730 + command[0]*4, 4))
    cpu.emu_start(0x1507BCD0, target, count=100)
    require(cpu.reg_read(UC_MIPS_REG_PC) == target and
            cpu.reg_read(UC_MIPS_REG_0 + 31) == 0x1507BD68 and
            cpu.mem_read(0xD1890, 4) == command[1:], ("dispatch", pc))


def census(image, bank):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    for opcode, handler in [(0x48, 0x1507B578), (0xC0, 0x15079B30)]:
        require(cpu.mem_read(0x86730 + opcode*4, 4) == struct.pack(">I", handler), opcode)
    tables = lookups = hit_tables = records = 0
    boxes, starts, selects, embedded = set(), set(), set(), set()
    fields, operations = Counter(), Counter()
    for identity, data in bank.items():
        table, hits = struct.unpack_from(">II", data)
        if not table:
            require(not hits, identity)
            continue
        entries = {}
        for cursor in range(table, len(data), 8):
            relative, script_id = struct.unpack_from(">IB", data, cursor)
            if not relative:
                break
            require(script_id not in entries and relative + 16 < table, (identity, script_id))
            entries[script_id] = relative + 16
        else:
            raise ValueError(f"missing script terminator in resource {identity}")
        check_lookup(cpu, identity, data, table, entries)
        tables += bool(entries)
        lookups += len(entries)
        offsets = sorted(set(entries.values()))
        if hits:
            # The scanner indexes 40-byte records from header word 1 up to script data.
            extent = offsets[0] - hits
            require(extent > 0 and extent % 40 == 0, (identity, extent))
            hit_tables += 1
            records += extent // 40
            for index in range(extent // 40):
                flags, = struct.unpack_from(">H", data, hits + 40*index + 0x24)
                if flags & 0x80:
                    boxes.add((identity, index+1))
        # Walk each distinct interval once, including aliases. This is a linear
        # decoding of the stored bytes, not a claim about dynamic cursor jumps.
        for begin, end in zip(offsets, offsets[1:] + [table]):
            starts.add((identity, begin))
            pc = begin
            while pc < end:
                size = 1 if data[pc] >= 0xF7 else 5
                if pc + size > end:
                    require(not any(data[pc:end]), (identity, pc, "nonzero tail"))
                    break
                if data[pc] == 0xC0:
                    dispatch(cpu, pc, data[pc:pc+5])
                    fields[data[pc+3]] += 1
                    operations[data[pc+4]] += 1
                    require(1 <= data[pc+3] <= 11 and data[pc+4] <= 6, (identity, pc))
                if data[pc] == 0x48 and (identity, data[pc+1]) in BOXES:
                    selects.add((identity, pc, data[pc+1]))
                for pos in range(pc+1, min(pc+size, end-4)):
                    if data[pos] == 0xC0 and not 1 <= data[pos+3] <= 11 and data[pos+4] <= 6:
                        dispatch(cpu, pc, data[pc:pc+5])
                        embedded.add((identity, pos, data[pc]))
                pc += size
    require((len(bank), tables, lookups, len(starts)) == (152, 119, 1076, 1054), "script census")
    require((hit_tables, records, boxes) == (49, 191, BOXES), "hit census")
    require(selects == {(96, 260, 1)}, selects)
    require(sum(fields.values()) == 375 and len(embedded) == 9, (fields, embedded))
    print(f"{lookups} guest lookups, {len(starts)} scripts, {records} hit records, {len(boxes)} boxes")
    print("0xC0 fields", sorted(fields.items()), "operations", sorted(operations.items()))
    print("Apparent out-of-range operands by enclosing opcode", Counter(hex(op) for _, _, op in embedded))


if __name__ == "__main__":
    bank = dict(resources())
    for path in ("conker.us.bin", "build/conker.us.bin"):
        print(path)
        census((ROOT / "conker" / path).read_bytes(), bank)
