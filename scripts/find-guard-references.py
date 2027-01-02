#!/usr/bin/env python3
"""Find matching instruction spans in guard-free US C slots for fixed-size edits.

Keep register numbers, shifts, arithmetic immediates and branch distances.
Ignore absolute jump destinations, LUI constants and load/store displacements.
These are reference candidates only. A match does not establish equivalent C.
"""
from collections import defaultdict
import csv
import hashlib
from pathlib import Path
import runpy
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_optional_bool, parse_optional_word

inventory = runpy.run_path(str(ROOT / "scripts/verify-assembly-inventory.py"))
SEGMENTS = {"init": (0x10001000, 0x1000), "game": (0x15000000, 0x2D4B0),
            "debugger": (0x16000000, 0x255880)}
WIDTH = 5


def shape(word):
    op = word >> 26
    if op in (2, 3):
        return word & 0xFC000000
    if op in (15, 26, 27) or (op >= 32 and op != 47):
        return word & 0xFFFF0000
    return word


def load():
    code = (GAME / "conker.us.bin").read_bytes()
    if hashlib.sha1(code).hexdigest() != (GAME / "conker.us.sha1").read_text().strip():
        raise ValueError("US code checksum mismatch")
    sections, symbols = inventory["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    slots, edits, resized = {}, defaultdict(set), set()
    with (GAME / "progress.csv").open() as stream:
        for row in csv.DictReader(stream):
            if row["language"] != "c" or row["version"] != "us":
                continue
            section = row["section"]
            name = row["function"]
            key = row["filename"], name
            pc, size = int(row["offset"]), int(row["length"])
            base, start = SEGMENTS[section]
            addr, data = sections["." + section]
            raw = code[start + pc - base:start + pc - base + size]
            if (key in slots or ("." + section, name, pc) not in symbols or pc < max(base, addr)
                    or size <= 0 or size % 4 or len(raw) != size
                    or raw != data[pc - addr:pc - addr + size]):
                raise ValueError(f"Check linked slot {key}")
            slots[key] = tuple(shape(w) for w, in struct.iter_unpack(">I", raw))
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        for row in csv.DictReader(stream):
            key = row["filename"], row["function"]
            pos, rem = divmod(int(row["offset"], 0), 4)
            if key not in slots or rem or pos < 0 or pos in edits[key]:
                raise ValueError(row)
            edits[key].add(pos)
            if parse_optional_bool(row["omit"]) or parse_optional_word(row["insert_after"]) is not None:
                resized.add(key)
    return slots, edits, resized


def matches(slots, edits, resized):
    # Index only windows overlapping a guard, then scan the unguarded pool once.
    windows = defaultdict(list)
    for key in edits.keys() - resized:
        words = slots[key]
        if max(edits[key]) >= len(words):
            raise ValueError(key)
        for i in range(len(words) - WIDTH + 1):
            if any(j in edits[key] for j in range(i, i + WIDTH)):
                windows[words[i:i+WIDTH]].append((key, i))
    best = {}
    for ref, words in slots.items():
        if ref in edits:
            continue
        for j in range(len(words) - WIDTH + 1):
            for key, i in windows.get(words[j:j+WIDTH], ()):
                target = slots[key]
                a, b = i, i + WIDTH
                delta = j - i
                while a and a + delta and target[a-1] == words[a+delta-1]:
                    a -= 1
                while b < len(target) and b + delta < len(words) and target[b] == words[b+delta]:
                    b += 1
                covered = sum(n in edits[key] for n in range(a, b))
                rank = (-covered, a-b, ref, a, a+delta)
                if key not in best or rank < best[key]:
                    best[key] = rank
    for key, (neg, length, ref, at, other) in best.items():
        yield (len(edits[key]) + neg, len(edits[key]), -neg, -length,
               key[1], key[0], at, ref[1], ref[0], other)


if __name__ == "__main__":
    slots, edits, resized = load()
    result = sorted(matches(slots, edits, resized), key=lambda r: (r[0], -r[3], r[1], r[4]))
    print(len(slots), "C slots,", len(edits), "guarded,", len(resized),
          "length edits,", len(result), "with references", file=sys.stderr)
    out = csv.writer(sys.stdout, lineterminator="\n")
    out.writerow("uncovered guards covered words target unit start_word reference reference_unit reference_word".split())
    out.writerows(result)
