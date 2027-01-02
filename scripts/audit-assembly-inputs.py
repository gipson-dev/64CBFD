#!/usr/bin/env python3
"""Find possible incoming MIPS temporary and HI/LO reads on direct paths."""
import csv
from collections import deque
from pathlib import Path
import runpy
import struct
import sys

stack = runpy.run_path(str(Path(__file__).with_name("audit-assembly-stack.py")))
inventory = stack["inventory"]
TEMPS = frozenset((*range(8, 16), 24, 25, 32, 33))
NAMES = {32: "hi", 33: "lo"}


def operands(w):
    """Integer reads and writes only. Unknown operations stop a path."""
    op, rs, rt, rd, fn = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w & 63
    if op == 0:
        if fn in (0, 2, 3, 56, 58, 59, 60, 62, 63):
            return {rt}, {rd}
        if fn in (4, 6, 7, 20, 22, 23, 32, 33, 34, 35, 36, 37, 38, 39, 42, 43, 44, 45, 46, 47):
            return {rs, rt}, {rd}
        if fn in (8, 9):
            return {rs}, {rd} if fn == 9 else set()
        if fn in (12, 13, 15):
            return set(), set()
        if fn in (16, 18):
            return {32 if fn == 16 else 33}, {rd}
        if fn in (17, 19):
            return {rs}, {32 if fn == 17 else 33}
        if 24 <= fn <= 31:
            return {rs, rt}, {32, 33}
        if fn in (48, 49, 50, 51, 52, 54):
            return {rs, rt}, set()
    if op in (2, 3):
        return set(), set()
    if op in (1, 6, 7, 22, 23, 47, 49, 50, 53, 54, 57, 58, 61, 62):
        return {rs}, set()
    if op in (4, 5, 20, 21, 40, 41, 42, 43, 44, 45, 46, 63):
        return {rs, rt}, set()
    if op in (26, 27, 34, 38, 56, 60):
        return {rs, rt}, {rt}
    if op in (*range(8, 16), 24, 25, 32, 33, 35, 36, 37, 39, 48, 52, 55):
        return {rs}, {rt}
    if op in (16, 17, 18):
        if rs in (0, 1, 2):
            return set(), {rt}
        if rs in (4, 5, 6):
            return {rt}, set()
        if rs == 8 or rs >= 16:
            return set(), set()
    return None


def trace(start, words, inputs=TEMPS, decode=operands):
    """Union possible unmodified inputs at each PC. Calls kill temporaries."""
    pending = deque([(start, inputs)])
    seen = {}
    reads, unknown = set(), set()
    end = start + 4 * len(words)

    def step(pc, live):
        pair = decode(words[(pc - start) // 4])
        if pair is None:
            unknown.add(pc)
            return frozenset()
        used, written = pair
        reads.update((pc, reg) for reg in live & used)
        return live - written

    while pending:
        pc, live = pending.popleft()
        if not start <= pc < end:
            continue
        live = live - seen.get(pc, frozenset())
        if not live:
            continue
        seen[pc] = seen.get(pc, frozenset()) | live
        w = words[(pc - start) // 4]
        after = step(pc, live)
        flow = inventory["transfers"](pc, w)
        if not flow:
            pending.append((pc + 4, after))
            continue
        kind, target, resume = flow
        if kind in ("break", "syscall", "eret") or pc + 4 >= end:
            continue
        op, rt = w >> 26, w >> 16 & 31
        likely = (20 <= op <= 23 or (op == 1 and rt in (2, 3, 18, 19))
                  or (op in (16, 17, 18) and bool(rt & 2)))
        delayed = after if likely and kind == "never" else step(pc + 4, after)
        if kind in ("jump", "branch"):
            pending.append((target, delayed))
        # A conditional link can fall through without invoking the callee.
        if resume and kind not in ("jal", "jalr"):
            if kind == "link" and not (w >> 21 & 31):
                continue
            pending.append((pc + 8, after if likely else delayed))
    return reads, unknown


def decoder_calls(base, data):
    """Check the extra arguments passed to the coupled Init table builder."""
    expected = {
        0x10006540: (0x24070000, 0x240F0000, 0xA38, 0xA3C),
        0x10006794: (0x3C0F8003, 0x25EFC16F, 0xA38, 0xA3C),
        0x100067D8: (0x3C0F8003, 0x25EFC18E, 0xA3A, 0xA40),
        0x1000714C: (0x3C0F8003, 0x25EFC16F, 0x9C8, 0x9CC),
        0x10007194: (0x3C0F8003, 0x25EFC18E, 0x9D0, 0x9D4),
    }
    jal = 0x0C000000 | ((0x1000696C >> 2) & 0x3FFFFFF)
    sites = {base + off for off in range(0, len(data) - 3, 4)
             if struct.unpack_from(">I", data, off)[0] == jal}
    if sites != set(expected):
        raise ValueError(f"Changed decoder calls: {sorted(sites)}")
    for pc, (prefix, t7, t8, t9) in expected.items():
        setup = struct.unpack_from(">5I", data, pc - base - 12)
        if setup != (prefix, t7, 0x27B80000 | t8, jal, 0x27B90000 | t9):
            raise ValueError(f"Changed decoder arguments at {pc:08X}")


def report(inputs=TEMPS, decode=operands, names=NAMES):
    game = stack["game"]
    sections, _ = inventory["read_elf"]((game / "build/conker.us.elf").read_bytes())
    decoder_calls(*sections[".init"])
    for row in stack["report"]():
        name, section, size, screen, group = row[:5]
        base, data = sections["." + section]
        start = int(row[-2], 16)
        _, end = inventory["MIXED_CODE"].get(name, (start, start + size))
        words = struct.unpack_from(f">{(end-start)//4}I", data, start - base)
        reads, unknown = trace(start, words, inputs, decode)
        sites = ",".join(f"{pc:08X}:" + names.get(reg, f"r{reg}") for pc, reg in sorted(reads))
        yield (name, section, size, screen, group, sites,
               ",".join(f"{pc:08X}" for pc in sorted(unknown)), row[-1])


if __name__ == "__main__":
    rows = list(report())
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    writer.writerow("symbol section bytes screen classification possible_inputs unknown retention_evidence".split())
    writer.writerows(rows)
