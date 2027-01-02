"""Find unchanged stack accesses overlapping candidate slot moves.

Run from the repository root after linking. This is a lexical screen.
An overlap can represent disjoint lifetimes or mutually exclusive paths.
"""
import csv
import io
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset

# Scalar access sizes for the memory opcodes in rank_guards.report_stack.
SIZES = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2, 39: 4, 40: 1, 41: 2,
         43: 4, 49: 4, 53: 8, 55: 8, 57: 4, 61: 8, 63: 8}


def access(word):
    if (word >> 21) & 31 != 29:
        return None
    size = SIZES.get(word >> 26)
    if not size:
        return None
    offset = (word & 65535) - ((word & 32768) << 1)
    return offset, size


def overlaps(words, moves):
    """Return unchanged instruction offsets touching either byte range."""
    raw, retail = set(), set()
    for pos, (old, new) in moves.items():
        item = access(words[pos // 4])
        if pos % 4 or not item or item[0] != new:
            raise ValueError(f"Linked stack operand disagrees at {pos:#x}")
        size = item[1]
        raw.update(range(old, old + size))
        retail.update(range(new, new + size))
    hits = [], []
    for i, word in enumerate(words):
        item = access(word)
        if 4 * i in moves or not item:
            continue
        start, size = item
        for slots, offsets in zip((raw, retail), hits):
            if not slots.isdisjoint(range(start, start + size)):
                offsets.append(4 * i)
    return hits


def report():
    data = subprocess.check_output(
        [sys.executable, "-B", "../tools/rank_guards.py", "--stack"], cwd=GAME, text=True)
    groups = defaultdict(list)
    for row in csv.DictReader(io.StringIO(data)):
        if int(row["other_edits"]) == 0:
            groups[row["function"]].append(row)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    with (GAME / "retail_layout.us.txt").open() as stream:
        layout = {r[2]: r for r in csv.reader(stream) if len(r) == 5}
    out = csv.writer(sys.stdout, lineterminator="\n")
    out.writerow(["function", "edits", "raw_overlap_sites", "retail_overlap_sites", "status"])
    for name, rows in groups.items():
        if any(r["op"].endswith("addiu") for r in rows):
            out.writerow([name, len(rows), "", "", "address arithmetic"])
            continue
        _, unit, _, start, end = layout[name]
        if unit != rows[0]["filename"] or len(rows) != int(rows[0]["edits"]):
            raise ValueError(name)
        size = int(end, 0) - int(start, 0)
        pos = elf_slot_offset(elf, int(start, 0), size)
        words = struct.unpack_from(f">{size // 4}I", elf, pos)
        moves = {int(r["offset"], 0): (int(r["raw_sp"], 0), int(r["retail_sp"], 0))
                 for r in rows}
        old, new = overlaps(words, moves)
        out.writerow([name, len(rows), " ".join(map(hex, old)), " ".join(map(hex, new)),
                      "overlap" if old or new else "no direct overlap"])


if __name__ == "__main__":
    report()
