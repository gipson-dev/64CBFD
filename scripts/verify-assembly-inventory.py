#!/usr/bin/env python3
"""Recheck Note 3626 slots and screen remaining Game frames for split ownership."""

import argparse
from collections import Counter, defaultdict
import csv
import hashlib
from pathlib import Path
import re
import struct


ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
INVENTORY = ROOT / "DOCS/WORKING_NOTES/3626-assembly-ef2126c6.tsv"
SNAPSHOT = "96044c565541f050e9daaad3984adf17599a6334519d0d5010be4b88426a061f"
# Classifications from follow-up audits. Keep the historical TSV immutable.
RETAINED_FRAMES = {
    "func_150A6860": "handwritten billboard renderer with shared interior labels (Note 3562)",
    "func_150A7DF0": "rotation matrix with custom stack and single saves (Note 3366)",
}

REVIEW = {
    "func_15001460": "stack-dependent triangle bounds across display lists (Note 3965)",
    "func_15001A08": "checksum boundary and PI access",
    "func_150183D0": "shared decoder frame",
    "func_15018500": "shared decoder helper",
    "func_15044660": "stack-dependent collision bounds",
    "func_150538CC": "stack-dependent cached target fallback",
    "func_1505C7D8": "stack-dependent box hit coordinates (Note 3906)",
    "func_1506D2E8": "separate command 16 no-op at 1506D4EC (Note 3923)",
    "func_15079B30": "script field fallback reuses the previous stack destination (Note 3960)",
    "func_150A4B04": "split register-save and exit paths",
}
WORD = re.compile(r"/\*\s*\w+\s+([0-9a-fA-F]{8})\s+([0-9a-fA-F]{8})\s*\*/")


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_elf(data):
    """Return executable sections, Game data and section-qualified symbol addresses."""
    require(data[:6] == b"\x7fELF\x01\x02" and data[18:20] == b"\0\x08",
            "expected big-endian ELF32 MIPS")
    offset, = struct.unpack_from(">I", data, 32)
    stride, count, strings = struct.unpack_from(">HHH", data, 46)
    headers = [struct.unpack_from(">10I", data, offset + i * stride) for i in range(count)]

    def name(table, index):
        start = headers[table][4] + index
        return data[start:data.index(b"\0", start)].decode()

    names = [name(strings, h[0]) for h in headers]
    sections = {}
    symbols = set()
    for section, h in zip(names, headers):
        _, kind, flags, address, pos, size, link, _, _, entry_size = h
        if kind == 1 and (flags & 4 or section == ".game_data"):
            require(section not in sections, f"duplicate section {section}")
            sections[section] = address, data[pos:pos + size]
        if kind == 2:  # SHT_SYMTAB
            for i in range(pos, pos + size, entry_size):
                key, value, _, _, _, index = struct.unpack_from(">IIIBBH", data, i)
                if index < count:
                    symbols.add((names[index], name(link, key), value))
    return sections, symbols


def screen_frame(row, address, code):
    """Distinguish omitted trailing zeros from instructions in adjacent files."""
    path = ROOT / row["source"]
    parts = [path]
    if row["symbol"] == "func_150A4B04":
        parts.extend(path.with_name(f"func_{suffix}.s") for suffix in ("150A4EF4", "150A4F5C"))
    cursor = 0
    labels = []
    for part in parts:
        text = part.read_text(encoding="utf8")
        labels.extend(re.findall(r"^\s*glabel\s+(\w+)", text, re.M))
        for pc, word in WORD.findall(text):
            require(int(pc, 16) == address + cursor and
                    bytes.fromhex(word) == code[cursor:cursor + 4], f"{part.name} at {pc}")
            cursor += 4
    require(cursor and not any(code[cursor:]), f"unaccounted instructions in {path.name}")
    if labels != [row["symbol"]] or cursor != len(code):
        print(f"{row['symbol']}  labels={','.join(labels)}  trailing zero words={(len(code)-cursor)//4}")
    symbol = row["symbol"]
    return symbol not in REVIEW and symbol not in RETAINED_FRAMES and labels == [symbol]


def data_references(candidates, current, game_data, reference):
    """Find aligned entry and interior addresses without inferring callers from data."""
    base, data = game_data
    require(base == 0x80082B20 and len(data) == 189088 and
            data == reference[0x2275E0:0x2275E0 + len(data)], "Game data differs from retail")
    words = defaultdict(list)
    for offset, (word,) in enumerate(struct.iter_unpack(">I", data)):
        if 0x15000000 <= word < 0x15200000 and word % 4 == 0:
            words[word].append(base + offset * 4)
    for index, target in {30: 0x150ED748, 31: 0x150CE740, 36: 0x150BDB70, 38: 0x150C3230}.items():
        require(0x80086014 + index * 4 in words[target], f"actor table index {index} changed")
    result = {}
    for key in candidates:
        start = int(current[key]["offset"])
        end = start + int(current[key]["length"])
        interior = [(site, pc) for pc in range(start + 4, end, 4) for site in words.get(pc, ())]
        result[key] = words.get(start, []), sorted(interior)
    return result


def show_callers(candidates, current, game, refs):
    """List direct JAL sites in progress extents. Indirect calls need separate review."""
    base, data = game
    calls = defaultdict(list)
    for item in current.values():
        if item["section"] != "game":
            continue
        start = int(item["offset"])
        for pc in range(start, start + int(item["length"]), 4):
            word, = struct.unpack_from(">I", data, pc - base)
            if word >> 26 == 3:
                target = ((pc + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
                calls[target].append(f"{item['function']}({item['language']})@{pc:08X}")
    print("symbol\tbytes\tdirect JAL sites in Game progress extents\tGame data entry words"
          "\tinterior words (count, first site and target)")
    for key in sorted(candidates, key=lambda k: int(current[k]["length"])):
        row = current[key]
        sites = calls[int(row["offset"])]
        entries, interior = refs[key]
        addresses = ", ".join(f"{pc:08X}" for pc in entries)
        detail = f"{len(interior)} ({interior[0][0]:08X}->{interior[0][1]:08X})" if interior else "-"
        print(f"{key}\t{row['length']}\t{', '.join(sites) or '-'}\t{addresses or '-'}\t{detail}")


def verify_animation_entries(reference, sections):
    """Check the animation command pointers, including the second entry in slot 119."""
    base, data = sections[".game_data"]
    text_base, code = sections[".game"]
    table = 0x800863FC - base
    entries = {16: 0x1506D4EC, 100: 0x150727F0, 119: 0x1506D2E8, 122: 0x15072420}
    for command, address in entries.items():
        offset = table + command * 4
        retail = 0x2275E0 + (0x800863FC - 0x80082B20) + command * 4
        require(data[offset:offset + 4] == reference[retail:retail + 4] ==
                struct.pack(">I", address), f"animation command {command} target changed")
    tail = entries[16] - text_base
    require(code[tail:tail + 8] == bytes.fromhex("03e0000800000000"),
            "animation command 16 lost its independent return")


def verify_script_tables(sections):
    """Pin command 0xC0 and its field and operation switches, including the shared case."""
    base, data = sections[".game_data"]
    entry = 0x15079B30
    command, = struct.unpack_from(">I", data, 0x80086730 - base + 0xC0 * 4)
    require(command == entry, "script command 0xC0 moved")
    fields = (0x80, 0xE4, 0x120, 0x15C, 0x15C, 0x208, 0x260, 0x298, 0x2EC, 0x318, 0x33C)
    operations = (0x358, 0x368, 0x378, 0x390, 0x3A0, 0x3B8, 0x3D0)
    for address, offsets in ((0x8009A19C, fields), (0x8009A1C8, operations)):
        targets = struct.unpack_from(f">{len(offsets)}I", data, address - base)
        require(targets == tuple(entry + offset for offset in offsets),
                f"script switch targets changed at {address:08X}")


def verify_triangle_calls(sections):
    """Keep the three display-list passes and the segment-one reset under review."""
    base, code = sections[".game"]
    jal = 0x0C000000 | ((0x15001460 >> 2) & 0x03FFFFFF)
    sites = [base + i for i in range(0, len(code), 4) if struct.unpack_from(">I", code, i)[0] == jal]
    require(sites == [0x150036C4, 0x150036EC, 0x150037C0], "triangle builder calls changed")
    require(struct.unpack_from(">5I", code, 0x15003770 - base) == (
        0x24190001, 0x3C01800D, 0xA0392C68, 0x3C01800D, 0xAC202C2C
    ), "segment-one setup changed before the object pass")


def verify(callers=False):
    snapshot = INVENTORY.read_bytes().replace(b"\r\n", b"\n")
    require(hashlib.sha256(snapshot).hexdigest() == SNAPSHOT, "inventory changed")
    rows = list(csv.DictReader(snapshot.decode().splitlines(), delimiter="\t"))
    with (GAME / "progress.csv").open(newline="", encoding="utf8") as stream:
        progress = [r for r in csv.DictReader(stream) if r["language"] in ("c", "asm")]
    current = {r["function"]: r for r in progress}
    require(len(current) == len(progress), "duplicate progress symbols")
    reference = (GAME / "conker.us.bin").read_bytes()
    sections, symbols = read_elf((GAME / "build/conker.us.elf").read_bytes())
    verify_animation_entries(reference, sections)
    verify_script_tables(sections)
    verify_triangle_calls(sections)
    remaining = Counter()
    pending = {r["function"] for r in progress if r["language"] == "asm"}
    candidates = []
    live_bytes = 0
    for row in rows:
        key = row["symbol"]
        item = current[key]
        section = "." + row["section"]
        addr, rom, size = int(row["address"], 16), int(row["rom"], 16), int(row["bytes"])
        require((item["section"], int(item["offset"]), int(item["length"])) ==
                (row["section"], addr, size), f"progress extent changed for {key}")
        require((section, key, addr) in symbols, f"linked symbol moved or missing for {key}")
        base, data = sections[section]
        start = addr - base
        code = data[start:start + size]
        require(start >= 0 and len(code) == size and code == reference[rom:rom + size] and
                hashlib.sha256(code).hexdigest() == row["sha256"], f"slot mismatch for {key}")
        if item["language"] == "asm":
            pending.remove(key)
            remaining[row["section"]] += 1
            live_bytes += size
            if row["classification"] == "frame-candidate" and screen_frame(row, addr, code):
                candidates.append(key)
    require(not pending, f"assembly outside snapshot: {sorted(pending)}")
    print(f"{len(rows)} original slots verified, {sum(remaining.values())} assembly ({live_bytes} bytes)")
    print(dict(remaining))
    print(f"{len(candidates)} frames for further ABI and caller review")
    for key, reason in RETAINED_FRAMES.items():
        if current[key]["language"] == "asm":
            print(f"Retain {key} for {reason}")
    for key, reason in REVIEW.items():
        if current[key]["language"] == "asm":
            print(f"Hold {key} for {reason}")
    refs = data_references(candidates, current, sections[".game_data"], reference)
    if callers:
        show_callers(candidates, current, sections[".game"], refs)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--callers", action="store_true", help="show direct JAL sites and aligned Game data references by frame size")
    verify(parser.parse_args().callers)
