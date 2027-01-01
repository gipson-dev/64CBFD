#!/usr/bin/env python3
"""Rescreen live US assembly slots and incoming transfers from all code sections."""
import csv
import hashlib
from collections import Counter, defaultdict, deque
from pathlib import Path
import runpy
import struct
import sys

inventory = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))
game = inventory["GAME"]


def entry_inputs(words):
    """Report possible private inputs in the straight-line entry prefix only.

    Stop on a transfer or an unhandled opcode. GPR saves of callee-saved
    registers are ordinary. A first use is a review lead, not an ABI proof.
    """
    defined = set()
    inputs = set()
    for pc, word in words:
        op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        fn = word & 63
        read, write = [], []
        if inventory["transfers"](pc, word):
            break
        if op == 0:
            if fn in (0, 2, 3, 56, 58, 59, 60, 62, 63):
                read, write = [rt], [rd]
            elif fn in (16, 18):
                write = [rd]
            elif fn in (24, 25, 26, 27, 28, 29, 30, 31):
                read = [rs, rt]
            elif fn in (4, 6, 7) or 32 <= fn <= 47:
                read, write = [rs, rt], [rd]
            else:
                break
        elif op in (8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 32, 33, 35, 36, 37, 39, 55):
            read, write = [rs], [rt]
        elif op in (40, 41, 43, 63):
            read = [rs, rt]
        elif op in (49, 53):
            read, write = [rs], [32 + rt]
            if op == 53:
                write.append(32 + (rt ^ 1))
        elif op in (57, 61):
            read = [rs, 32 + rt]
        elif op == 17 and rs in (0, 4):
            read, write = ([32 + rd], [rt]) if rs == 0 else ([rt], [32 + rd])
        elif op == 17 and rs in (16, 17, 20, 21):
            read = [32 + rd]
            if fn <= 3 or fn >= 48:
                read.append(32 + rt)
            if fn < 48:
                write = [32 + (word >> 6 & 31)]
        else:
            break
        for reg in set(read) - defined:
            if 8 <= reg <= 15 or reg in (24, 25):
                inputs.add(f"r{reg}")
            if 32 <= reg < 52 and reg not in range(44, 48):
                inputs.add(f"f{reg-32}")
        defined.update(write)
    return ",".join(sorted(inputs))


def scan():
    """Check every current assembly slot before emitting any report."""
    snapshot = inventory["INVENTORY"].read_bytes().replace(b"\r\n", b"\n")
    if hashlib.sha256(snapshot).hexdigest() != inventory["SNAPSHOT"]:
        raise ValueError("Historical inventory checksum mismatch")
    reference = (game / "conker.us.bin").read_bytes()
    if hashlib.sha1(reference).hexdigest() != (game / "conker.us.sha1").read_text().strip():
        raise ValueError("US code checksum mismatch")
    sections, symbols = inventory["read_elf"]((game / "build/conker.us.elf").read_bytes())
    with (game / "progress.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["language"] in ("asm", "c")]
    history = {r["symbol"]: r for r in csv.DictReader(
        snapshot.decode().splitlines(), delimiter="\t")}
    code = {}
    owners = {}
    incoming = defaultdict(set)
    shared = defaultdict(set)
    returns = defaultdict(set)
    indirect = defaultdict(set)
    seen = defaultdict(set)
    work = deque()
    for row in rows:
        name = row["function"]
        lo = int(row["offset"])
        end = lo + int(row["length"])
        section = "." + row["section"]
        base, data = sections[section]
        if row["language"] == "asm" and ("." + row["section"], name, lo) not in symbols:
            raise ValueError(name)
        if lo % 4 or end % 4 or lo < base or end > base + len(data) or end <= lo:
            raise ValueError((name, lo, end))
        if name in code:
            raise ValueError(f"Duplicate symbol {name}")
        code[name] = (lo, end, base, data)
        for pc in range(lo, end, 4):
            if pc in owners:
                raise ValueError((name, owners[pc], pc))
            owners[pc] = name
        work.append((name, lo))

    # Re-enter at every direct target, including labels inside another slot.
    # A delay slot covered along one path can also be an independent entry.
    visited = set()
    while work:
        name, entry = work.popleft()
        if (name, entry) in visited:
            continue
        visited.add((name, entry))
        lo, end, base, data = code[name]
        coverage = set()
        exits, jumps, ret = inventory["walk_slot"](data, base, lo, end, entry, coverage)
        returns[name].update(ret)
        indirect[name].update(jumps)
        seen[name].update(coverage)
        for pc in coverage:
            word, = struct.unpack_from(">I", data, pc - base)
            flow = inventory["transfers"](pc, word)
            if flow and flow[0] in ("jal", "link") and flow[1] is not None:
                exits.add((pc, flow[0], flow[1]))
        for pc, kind, target in exits:
            other = owners.get(target)
            if kind not in ("jal", "link"):
                shared[name].add((pc, kind, target))
            if other is None or other == name:
                continue
            incoming[other].add((pc, kind, target))
            if kind != "delay":
                work.append((other, target))

    for row in rows:
        if row["language"] != "asm":
            continue
        name = row["function"]
        lo, end, base, data = code[name]
        prior = history[name]
        rom = int(prior["rom"], 16)
        if (int(prior["address"], 16), int(prior["bytes"]), prior["section"]) != (
                lo, end - lo, row["section"]):
            raise ValueError(f"Changed slot for {name}")
        if data[lo-base:end-base] != reference[rom:rom+end-lo]:
            raise ValueError(f"Retail mismatch for {name}")
        hardware = []
        signed = []
        inputs = entry_inputs((pc, struct.unpack_from(">I", data, pc - base)[0])
                              for pc in range(lo, end, 4))
        for pc in sorted(seen[name]):
            w, = struct.unpack_from(">I", data, pc - base)
            op = w >> 26
            if op in (16, 47) or (op == 17 and (w >> 21 & 31) in (2, 6)) or (op == 0 and w & 63 == 12):
                hardware.append(pc)
            if op in (8, 24) or (op == 0 and w & 63 in (32, 34, 44, 46)):
                signed.append(pc)
        interior = sorted({t for _, _, t in incoming[name] if t != lo})
        linked = any(k not in ("jal", "link") for _, k, _ in incoming[name])
        if hardware:
            screen = "machine"
        elif shared[name] or linked or interior:
            screen = "boundary"
        elif indirect[name] or not returns[name]:
            screen = "control"
        elif signed:
            screen = "trapping"
        elif inputs:
            screen = "registers"
        else:
            screen = "inspect"
        yield (name, row["section"], end-lo, screen, len(seen[name])*4,
               len(incoming[name]), len(returns[name]), len(indirect[name]),
               len(hardware), len(signed), ",".join(f"{t:08X}" for t in interior),
               ",".join(f"{p:08X}-{k}-{t:08X}" for p, k, t in sorted(shared[name])),
               inputs, prior["classification"])


if __name__ == "__main__":
    results = list(scan())
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    writer.writerow(("symbol section bytes screen reached_bytes incoming returns indirect "
                     "machine_ops trapping_ops interior_targets exits prefix_inputs previous_class").split())
    writer.writerows(results)
    print(Counter(r[3] for r in results), file=sys.stderr)
