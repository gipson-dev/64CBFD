#!/usr/bin/env python3
"""Recheck Note 3626 slots and screen remaining Game frames for split ownership."""

import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import math
from pathlib import Path
import re
import struct


ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
INVENTORY = ROOT / "DOCS/WORKING_NOTES/3626-assembly-ef2126c6.tsv"
SNAPSHOT = "96044c565541f050e9daaad3984adf17599a6334519d0d5010be4b88426a061f"
# Classifications from follow-up audits. Keep the historical TSV immutable.
RETAINED_FRAMES = {
    "func_1505C7D8": "retail resource 96 box uses incoming hit coordinates (Note 4102)",
    "func_15044660": "camera probe depends on incoming stack bytes (Note 4101)",
    "func_150538CC": "cached route reads the previous stack user's search outputs (Note 4101)",
    "func_150183D0": "visibility row scan and shared decoder frame (Note 4100)",
    "func_15018500": "prefix tree builder with caller argument homes and s4 return (Note 4100)",
    "func_150A4B04": "actor triangle bounds with shared cleanup and register restore (Note 4100)",
    "func_150A6860": "handwritten billboard renderer with shared interior labels (Note 3562)",
    "func_150A7DF0": "rotation matrix with custom stack and single saves (Note 3366)",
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
    return symbol not in RETAINED_FRAMES and labels == [symbol]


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


# Keep the layout slots intact for byte comparisons. The zero at the end of
# the preceding slot is also the first entry of the quarter-wave table.
MIXED_CODE = {
    "D_150A9C40": (0x150AA470, 0x150AA4D0),
    "func_150AA814": (0x150AA814, 0x150AA98C),
}


def geometry_data(pc):
    return 0x150A9C3C <= pc < 0x150AA470 or 0x150AA98C <= pc < 0x150AA9A0


def verify_mixed_geometry(sections):
    base, code = sections[".game"]

    def words(pc, *expected):
        require(struct.unpack_from(f">{len(expected)}I", code, pc - base) == expected,
                f"geometry boundary or reference changed at {pc:08X}")

    words(0x150A8464, 0x3C12150B, 0x26529C3C)
    words(0x150A905C, 0x3C0D150B, 0x25AD9C3C)
    words(0x150A9C34, 0x01E00008, 0xE4910028, 0)
    table = struct.unpack_from(">513f", code, 0x150A9C3C - base)
    require(all(abs(v - math.sin(i * math.pi / 1024)) < 6e-7 for i, v in enumerate(table)),
            "quarter-wave table changed")
    vertex = b"%s%sv %f %f %f\n\0"
    require(code[0x150AA440-base:0x150AA470-base] ==
            vertex + b"%s%sp %f %f %f\n\0n %d %d %d %d\n\0\0", "mask prefix changed")
    words(0x150AA4C8, 0x03E00008, 0)
    words(0x150AA97C, 0x03200008, 0x24020000, 0x03200008, 0x24020001)
    require(code[0x150AA98C-base:0x150AA9A0-base] == vertex + bytes(4), "triangle suffix changed")


def game_calls(current, game):
    """Index aligned direct calls by target address."""
    base, data = game
    calls = defaultdict(list)
    for item in current.values():
        if item["section"] != "game":
            continue
        start = int(item["offset"])
        for pc in range(start, start + int(item["length"]), 4):
            if geometry_data(pc):
                continue
            word, = struct.unpack_from(">I", data, pc - base)
            if word >> 26 == 3:
                target = ((pc + 4) & 0xf0000000) | ((word & 0x3ffffff) << 2)
                calls[target].append((pc, item["function"]))
    return calls


def verify_registers(rows, current, game):
    """Recount the Game JAL sites in Note 3988 from the current linked image."""
    path = INVENTORY.with_name("3988-game-registers.tsv")
    with path.open(newline="", encoding="utf8") as stream:
        decisions = list(csv.DictReader(stream, delimiter="\t"))
    original = {r["symbol"]: r for r in rows if r["classification"] == "review-registers"}
    require(len(decisions) == len(original) and {r["symbol"] for r in decisions} == set(original),
            "incomplete or duplicate register decisions")
    calls = game_calls(current, game)
    owners = set()
    total = 0
    for item in decisions:
        name = item["symbol"]
        slot = original[name]
        require(item["address"] == slot["address"] and item["bytes"] == slot["bytes"]
                and item["role"] and item["retention_evidence"], f"missing register evidence for {name}")
        sites = sorted(calls[int(slot["address"], 16)])
        first = f"0x{sites[0][0]:08X}" if sites else "-"
        callers = {owner for _, owner in sites}
        require((len(sites), len(callers), first) ==
                (int(item["game_jals"]), int(item["caller_slots"]), item["first_jal"]),
                f"register callers changed for {name}")
        owners.update(callers)
        total += len(sites)
    print(f"{len(decisions)} register decisions verified, {total} Game JALs in {len(owners)} caller slots")


def show_callers(candidates, current, game, refs):
    """List direct JAL sites in progress extents. Indirect calls need separate review."""
    calls = game_calls(current, game)
    print("symbol\tbytes\tdirect JAL sites in Game progress extents\tGame data entry words"
          "\tinterior words (count, first site and target)")
    for key in sorted(candidates, key=lambda k: int(current[k]["length"])):
        row = current[key]
        sites = [f"{owner}({current[owner]['language']})@{pc:08X}"
                 for pc, owner in calls[int(row["offset"])]]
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


def transfers(pc, word):
    """Return (kind, direct target, continuation) for MIPS III control transfers.

    Continuations skip the delay instruction. A call may return even when the
    callee is outside this image. No target is inferred for register transfers.
    """
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    if op in (2, 3):
        target = ((pc + 4) & 0xF0000000) | ((word & 0x3FFFFFF) << 2)
        return ("jal", target, True) if op == 3 else ("jump", target, False)
    if op == 0 and word & 63 in (8, 9):
        if word & 63 == 9 and (word >> 11) & 31:
            return "jalr", None, True
        return ("return" if rs == 31 else f"jr-r{rs}"), None, False
    if op == 0 and word & 63 in (12, 13):
        return ("syscall" if word & 63 == 12 else "break"), None, False
    if word == 0x42000018:
        return "eret", None, False
    if op in (4, 5, 6, 7, 20, 21, 22, 23) or (
            op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19)) or (
            op in (16, 17, 18) and rs == 8):
        target = pc + 4 + 4 * ((word & 65535) - ((word & 32768) << 1))
        if op == 1 and rt in (16, 18) and not rs:
            return "never", None, True
        if op == 1 and rt >= 16:
            return "link", target, True
        if (op in (4, 20) and rs == rt) or (op in (6, 22) and not rs) or (
                op == 1 and rt in (1, 3) and not rs):
            return "branch", target, False
        if (op in (5, 21) and rs == rt) or (op in (7, 23) and not rs) or (
                op == 1 and rt in (0, 2) and not rs):
            return "never", None, True
        return "branch", target, True
    return None


def walk_slot(data, base, start, limit, entry, covered=None):
    """Trace from one instruction, allowing backward branches within its owner."""
    require(start <= entry < limit and entry % 4 == 0, "invalid slot entry")
    work = [entry]
    visited, exits, indirect, returns = set(), set(), set(), set()
    while work:
        pc = work.pop()
        if pc in visited:
            continue
        visited.add(pc)
        if covered is not None:
            covered.add(pc)
        word, = struct.unpack_from(">I", data, pc - base)
        flow = transfers(pc, word)
        if flow:
            kind, target, resume = flow
            if kind in ("syscall", "break", "eret"):
                indirect.add((pc, kind))
                continue
            annulled = kind == "never" and (
                word >> 26 in (21, 23) or (word >> 26 == 1 and (word >> 16) & 31 in (2, 18)))
            if covered is not None and not annulled and pc + 4 < limit:
                covered.add(pc + 4)
            if pc + 4 >= limit and not annulled:
                exits.add((pc, "delay", pc + 4))
            if kind == "return":
                returns.add(pc)
            elif kind.startswith("jr-"):
                indirect.add((pc, kind))
            if target is not None:
                if start <= target < limit:
                    work.append(target)
                elif kind not in ("jal", "link"):
                    exits.add((pc, kind, target))
            if not resume:
                continue
        following = pc + (8 if flow else 4)
        if following < limit:
            work.append(following)
        else:
            exits.add((pc, "resume" if flow else "fallthrough", following))
    return exits, indirect, returns


def assembly_boundaries(rows, current, sections):
    """Scan aligned references and walk each live assembly entry independently."""
    live = {r["symbol"]: r for r in rows if current[r["symbol"]]["language"] == "asm"}
    owners = {}
    for key, row in live.items():
        base = int(row["address"], 16)
        for pc in range(base, base + int(row["bytes"]), 4):
            require(pc not in owners, f"overlapping slot at {pc:08X}")
            owners[pc] = key
    incoming = defaultdict(set)
    for section in (".game", ".init", ".debugger"):
        base, data = sections[section]
        for i, (word,) in enumerate(struct.iter_unpack(">I", data)):
            pc = base + 4 * i
            if geometry_data(pc):
                continue
            flow = transfers(pc, word)
            if flow and flow[1] is not None:
                require(not geometry_data(flow[1]), f"transfer into geometry data at {pc:08X}")
            if flow and flow[1] in owners and owners.get(pc) != owners[flow[1]]:
                incoming[owners[flow[1]]].add((pc, flow[0], flow[1]))
    results = []
    for key, row in live.items():
        start = int(row["address"], 16)
        limit = start + int(row["bytes"])
        base, data = sections["." + row["section"]]
        lo, hi = MIXED_CODE.get(key, (start, limit))
        exits, indirect, returns = walk_slot(data, base, lo, hi, lo)
        for edge in exits:
            if edge[2] in owners:
                incoming[owners[edge[2]]].add(edge)
        results.append((key, row["classification"], start, incoming[key], exits, indirect, returns))
    return results


def signed_arithmetic(game, start, size):
    """Separate zero-operand copies and nonlocal paths from raw opcode counts."""
    base, code = game
    covered = set()
    walk_slot(code, base, start, start + size, start, covered)
    sites, copies = set(), set()
    for pc in range(start, start + size, 4):
        word, = struct.unpack_from(">I", code, pc - base)
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        if op == 8:
            sites.add(pc)
            if not rs or not word & 65535:
                copies.add(pc)
        elif op == 0 and word & 2047 in (32, 34):
            sites.add(pc)
            # SUB zero, reg can overflow for INT_MIN. ADD zero, reg cannot.
            if not rt or (not rs and word & 63 == 32) or (rs == rt and word & 63 == 34):
                copies.add(pc)
    require(sites - copies, f"no variable signed arithmetic at {start:08X}")
    extra = sites - covered
    expected = {
        0x150A751C: {0x150A75DC, 0x150A7610, 0x150A7640},
        0x150ADAF0: {0x150ADE24, 0x150ADE30, 0x150ADE6C, 0x150ADF88, 0x150ADFD4, 0x150AE040,
                     0x150AE050, 0x150AE078, 0x150AE080, 0x150AE208, 0x150AE24C},
    }
    require(extra == expected.get(start, set()), f"review indirect paths at {start:08X}")
    return (f"{len(sites)} signed encodings, {len(copies)} zero-operand copies, "
            f"{len(sites & covered)} on direct paths, {len(extra)} via guest tracing (4109)")


def show_decisions(rows, current, sections):
    """Reconcile the frozen classifications with later reviews and the live ELF."""
    original = {row["symbol"]: row for row in rows}
    with INVENTORY.with_name("3988-game-registers.tsv").open(encoding="utf8", newline="") as stream:
        registers = {r["symbol"]: r["retention_evidence"] for r in csv.DictReader(stream, delimiter="\t")}
    reasons = {
        "retain-init": "Boot, SDK or machine entry (976)",
        "shared-decoder": "Coupled decoder entries (976)",
        "shared-diagnostics": "Shared diagnostic entries (976)",
        "review-mmio": "Ordered device stores (3989)",
        "review-bitmap": "Inclusive fill with delay-slot increment and late count read (4107)",
        "retain-debugger": "CP0 TLB snapshot (3989)",
        "retain-handwritten": "64-bit generator state (4091)",
        "syscall": "System call (3986)",
    }
    private = {
        "func_150A4FA0": "Jumps into 150A3BAC",
        "func_150A5AB8": "Consumes t0 through t2 and produces t3",
        "func_150AC344": "Reads sp+0x150 and t0, writes f31 on return",
        "func_150AD364": "Consumes f26 and t2, uses gp as scratch",
        "func_151F8CF0": "Reads caller window pointer from sp+0xA0",
        "func_150A6538": "Stack arguments to 150A6568 and ra save at sp+0x20",
    }
    print("symbol\tsection\tbytes\toriginal_class\tretention_evidence")
    for key, group, start, incoming, exits, indirect, _ in assembly_boundaries(rows, current, sections):
        row = original[key]
        size = int(row["bytes"])
        if key in RETAINED_FRAMES:
            reason = RETAINED_FRAMES[key]
        elif group == "review-registers":
            reason = registers[key]
        elif group == "mixed-code-data":
            reason = {
                "D_150A9C40": "Table and strings precede 24-word mask using f0 through f5 (4108)",
                "func_150AA814": "94-word triangle test returns through t9 before string and padding (4108)",
            }[key]
        elif key in private:
            reason = private[key] + " (3986, 4091)"
        elif group == "handwritten-marker":
            reason = signed_arithmetic(sections[".game"], start, size)
        elif group in ("review-entry", "review-exit", "review-abi", "shared-control"):
            inbound = sorted(e for e in incoming if e[2] != start or e[1] not in ("jal", "link"))
            if group == "review-entry":
                require(any(edge[2] != start for edge in inbound), f"no interior entry for {key}")
            if group in ("review-exit", "review-abi"):
                require(exits or indirect, f"missing nonlocal exit for {key}")
            links = [f"{pc:08X} {kind} {target:08X}" for pc, kind, target in inbound + sorted(exits)]
            links.extend(f"{pc:08X} {kind}" for pc, kind in sorted(indirect))
            require(links, f"missing shared control evidence for {key}")
            reason = "Shared control (3986, 4091): " + ", ".join(links)
        else:
            require(group in reasons, f"unresolved {key} ({group})")
            reason = reasons[group]
        print(key, row["section"], size, group, reason, sep="\t")


def show_boundaries(rows, current, sections):
    """Print one tab-separated line per remaining slot, including isolated leaves."""
    print("symbol\toriginal_class\tentry_calls\tother_inbound\tdirect_exits\tregister_or_trap_exits\tra_sites")

    def edges(values):
        return ",".join(f"{pc:08X}:{kind}:{target:08X}" for pc, kind, target in sorted(values)) or "-"

    for key, group, start, incoming, exits, indirect, returns in assembly_boundaries(rows, current, sections):
        calls = {edge for edge in incoming if edge[1] in ("jal", "link") and edge[2] == start}
        print(key, group, len(calls), edges(incoming - calls), edges(exits),
              ",".join(f"{pc:08X}:{kind}" for pc, kind in sorted(indirect)) or "-",
              len(returns), sep="\t")


def interior_paths(rows, current, sections):
    """Report additional exit sites per distinct direct interior destination."""
    by_name = {r["symbol"]: r for r in rows}
    for key, _, start, incoming, exits, indirect, returns in assembly_boundaries(rows, current, sections):
        row = by_name[key]
        base, data = sections["." + row["section"]]
        sites = defaultdict(set)
        for pc, kind, target in incoming:
            if target != start and kind in ("jal", "link", "branch", "jump"):
                sites[target].add((pc, kind))
        for target in sorted(sites):
            lo, hi = MIXED_CODE.get(key, (start, start + int(row["bytes"])))
            direct, other, ra = walk_slot(data, base, lo, hi, target)
            yield key, target, sites[target], direct - exits, other - indirect, ra - returns


def show_interiors(rows, current, sections, reference):
    # Sources include converted callers outside the original assembly inventory.
    for name, offset, size in ((".init", 0x1000, 164048), (".game", 0x2D4B0, 2072880),
                               (".debugger", 0x255880, 19800)):
        data = sections[name][1]
        require(len(data) == size and data == reference[offset:offset + size],
                f"interior caller section mismatch in {name}")
    print("symbol\ttarget\tinbound\tadditional_exits\tadditional_register_or_trap\tadditional_ra")
    for key, target, sites, direct, other, ra in interior_paths(rows, current, sections):
        print(key, f"{target:08X}",
              ",".join(f"{pc:08X}:{kind}" for pc, kind in sorted(sites)),
              ",".join(f"{pc:08X}:{kind}:{dst:08X}" for pc, kind, dst in sorted(direct)) or "-",
              ",".join(f"{pc:08X}:{kind}" for pc, kind in sorted(other)) or "-",
              ",".join(f"{pc:08X}" for pc in sorted(ra)) or "-", sep="\t")


def retention_table(rows, current):
    """Count only explicit retention classes plus the syscall and MMIO writer."""
    required = {"retain-init", "retain-debugger", "retain-handwritten", "syscall", "review-mmio"}
    live = [r for r in rows if current[r["symbol"]]["language"] == "asm"]
    lines = ["| Section | Required ASM | Other retained ASM | Total ASM | ASM bytes |",
             "| --- | ---: | ---: | ---: | ---: |"]
    for section in ("total", "init", "game", "debugger"):
        group = [r for r in live if section == "total" or r["section"] == section]
        fixed = sum(r["classification"] in required for r in group)
        size = sum(int(r["bytes"]) for r in group)
        lines.append(f"| {section.title()} | {fixed:,} | {len(group) - fixed:,} | {len(group):,} | {size:,} |")
    return "\n".join(lines)


def verify(callers=False, boundaries=False, registers=False, interiors=False, decisions=False, retention=False):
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
    verify_mixed_geometry(sections)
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
    refs = data_references(candidates, current, sections[".game_data"], reference)
    if retention:
        table = retention_table(rows, current)
        print(table)
        require(table in (ROOT / "README.md").read_text(encoding="utf8"), "stale README assembly table")
    if decisions:
        show_decisions(rows, current, sections)
    if registers or decisions:
        verify_registers(rows, current, sections[".game"])
    if interiors:
        show_interiors(rows, current, sections, reference)
    if boundaries:
        show_boundaries(rows, current, sections)
    if callers:
        show_callers(candidates, current, sections[".game"], refs)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--callers", action="store_true", help="show direct JAL sites and aligned Game data references by frame size")
    parser.add_argument("--boundaries", action="store_true",
                        help="trace direct exits from assembly entries and screen aligned inbound references")
    parser.add_argument("--registers", action="store_true",
                        help="verify the Game register review table against linked direct callers")
    parser.add_argument("--interiors", action="store_true",
                        help="compare direct interior destinations with their primary slot entries")
    parser.add_argument("--decisions", action="store_true", help="show current retention evidence by live assembly slot")
    parser.add_argument("--retention", action="store_true", help="print and check README assembly counts")
    args = parser.parse_args()
    verify(args.callers, args.boundaries, args.registers, args.interiors, args.decisions, args.retention)
