"""Validate the compiler switch before binding the two tables to jtbl_8009F304."""
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.pad_generated_object import (ELF_HEADER, SECTION_HEADER, RELOCATION, SYMBOL,
                                        parse_object, read_c_string)

# US jump targets relative to evaluateScriptQuery. Commands 20 and 21 share a case.
OFFSETS = (0x2C, 0x48, 0x9C, 0xAC, 0xBC, 0xD0, 0xDC, 0xEC, 0xFC, 0x104, 0x114,
           0x124, 0x134, 0x144, 0x158, 0x168, 0x17C, 0x190, 0x1D4, 0x214, 0x1A0, 0x1A0)


def check(obj):
    data = obj.read_bytes()
    text, functions, refs = parse_object(obj)
    fn = functions["func_1509E3DC"]
    start = fn["value"]
    if fn["size"] != 604 or text[start+24:start+28] != bytes.fromhex("3c010000") or (
            text[start+32:start+36] != bytes.fromhex("8c2e006c") or
            refs.get(start+24) != [("R_MIPS_HI16", ".rodata")] or
            refs.get(start+32) != [("R_MIPS_LO16", ".rodata")]):
        raise ValueError("expected query switch at .rodata + 0x6c")
    header = ELF_HEADER.unpack_from(data)
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    def contents(section):
        return data[section[4]:section[4]+section[5]]

    names = contents(sections[header[13]])
    named = {read_c_string(names, s[0]): s for s in sections}
    table = named[".rodata"]
    rels = named[".rel.rodata"]
    symbols = sections[rels[6]]
    strings = contents(sections[symbols[6]])
    if sections[rels[7]] != table or table[5] != 208 or table[8] != 16:
        raise ValueError("unexpected switch section layout")
    offsets = []
    for offset, info in RELOCATION.iter_unpack(contents(rels)):
        if offset < 0x6C:
            continue
        sym = SYMBOL.unpack_from(data, symbols[4] + (info >> 8) * SYMBOL.size)
        if (info & 255) != 2 or read_c_string(strings, sym[0]) != ".text" or sym[1] != 0:
            raise ValueError("query case must use R_MIPS_32 against .text")
        offsets.append(offset)
    targets = struct.unpack_from(">22I", contents(table), 0x6C)
    if offsets != list(range(0x6C, 0xC4, 4)) or tuple(t-start for t in targets) != OFFSETS:
        raise ValueError("query switch target or binding changed")


if __name__ == "__main__":
    check(Path(sys.argv[1]))
