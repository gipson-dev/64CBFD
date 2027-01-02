#!/usr/bin/env python3
"""Review direct stack accesses relative to the incoming SP in retained US ASM.

Seed the primary entry, or the verified code span in mixed data. Calls are assumed to return with the same
SP. Stop at indirect exits, dynamic SP changes and slot boundaries. A read
can be an ordinary argument. These observations alone cannot approve a port.
"""
from collections import defaultdict, deque
from contextlib import redirect_stdout
import csv
import io
from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
entries = runpy.run_path(str(HERE / "audit-assembly-entries.py"))
inventory = entries["inventory"]
game = entries["game"]
LOAD = {32, 33, 34, 35, 36, 37, 38, 39, 48, 49, 52, 53, 55, 26, 27}
STORE = {40, 41, 42, 43, 44, 45, 46, 56, 57, 60, 61, 63}


def signed(word):
    return (word & 65535) - ((word & 32768) << 1)


def effect(word, delta):
    """Return the new SP offset or None if this instruction loses the offset."""
    op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
    if op in (8, 9, 24, 25) and rt == 29 and rs == 29:
        return delta + signed(word)
    if op == 0 and rd == 29 and word & 63 not in (8, 12, 13, 15, 17, 19, 24, 25, 26, 27):
        return None
    if rt == 29 and (op in (8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 48, 52, 55, 56, 60)
                     or 32 <= op <= 39 or (op in (16, 17, 18) and rs in (0, 1, 2))):
        return None
    return delta


def trace(start, words):
    pending = deque([(start, 0)])
    states = defaultdict(set)
    found = defaultdict(set)
    end = start + 4 * len(words)

    def step(pc, delta):
        word = words[(pc - start) // 4]
        op = word >> 26
        if word >> 21 & 31 == 29 and op in (LOAD | STORE):
            offset = delta + signed(word)
            if offset >= 0:
                found["read" if op in LOAD else "write"].add((pc, offset))
            if offset < delta:
                found["below_sp"].add((pc, offset))
        new = effect(word, delta)
        if new is None:
            found["dynamic"].add(pc)
        return new

    while pending:
        pc, delta = pending.popleft()
        if not start <= pc < end or delta is None or delta in states[pc]:
            continue
        if len(states[pc]) >= 16:
            found["limit"].add(pc)
            continue
        states[pc].add(delta)
        word = words[(pc - start) // 4]
        after = step(pc, delta)
        if after is None:
            continue
        flow = inventory["transfers"](pc, word)
        if flow is None:
            pending.append((pc + 4, after))
            continue
        kind, dest, resume = flow
        if kind in ("break", "syscall", "eret"):
            continue
        if pc + 4 >= end:
            found["outside_delay"].add(pc)
            continue
        op, rt = word >> 26, word >> 16 & 31
        likely = (20 <= op <= 23 or (op == 1 and rt in (2, 3, 18, 19))
                  or (op in (16, 17, 18) and bool(rt & 2)))
        delayed = after if likely and kind == "never" else step(pc + 4, after)
        if kind in ("branch", "jump"):
            pending.append((dest, delayed))
        if kind == "return" and delayed is not None:
            found["return"].add(delayed)
        if resume:
            if kind == "link":
                pending.append((pc + 8, delayed))
            pending.append((pc + 8, after if likely else delayed))
    return found


def report():
    sections, _ = inventory["read_elf"]((game / "build/conker.us.elf").read_bytes())
    with (game / "progress.csv").open(newline="") as stream:
        current = {r["function"]: r for r in csv.DictReader(stream)
                   if r["language"] in ("asm", "c")}
    slots = {k: int(r["offset"]) for k, r in current.items() if r["language"] == "asm"}
    with inventory["INVENTORY"].open(newline="") as stream:
        history = list(csv.DictReader(stream, delimiter="\t"))
    inventory["verify_mixed_geometry"](sections)
    decisions = io.StringIO()
    with redirect_stdout(decisions):
        inventory["show_decisions"](history, current, sections)
    decisions.seek(0)
    reader = csv.reader(decisions, delimiter="\t")
    if next(reader) != ["symbol", "section", "bytes", "original_class", "retention_evidence"]:
        raise ValueError("Changed assembly decision format")
    reasons = {r[0]: r[1:] for r in reader}
    for name, section, size, screen, *rest in entries["scan"]():
        address = slots.pop(name)
        base, data = sections["." + section]
        prior_section, extent, group, reason = reasons.pop(name)
        if (section, size, rest[-1]) != (prior_section, int(extent), group):
            raise ValueError(f"Changed decision for {name}")
        first, end = inventory["MIXED_CODE"].get(name, (address, address + size))
        if not address <= first < end <= address + size or (end - first) % 4:
            raise ValueError(f"Code outside slot for {name}")
        count = (end - first) // 4
        found = trace(first, struct.unpack_from(f">{count}I", data, first - base))

        def sites(key):
            return ",".join(f"{pc:08X}:{off:+X}" for pc, off in sorted(found[key]))
        def numbers(key):
            return ",".join(hex(v) for v in sorted(found[key]))
        yield (name, section, size, screen, rest[-1], sites("read"), sites("write"),
               numbers("return"), numbers("dynamic"), numbers("limit"), numbers("outside_delay"),
               sites("below_sp"), f"{first:08X}", reason)
    if slots or reasons:
        raise ValueError(f"Unreviewed assembly entries {sorted(set(slots) | set(reasons))}")


if __name__ == "__main__":
    rows = list(report())
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    writer.writerow(("symbol section bytes entry_screen prior_class incoming_reads incoming_writes "
                     "return_sp_deltas dynamic_sp state_limit external_delay below_sp entry retention_evidence").split())
    writer.writerows(rows)
