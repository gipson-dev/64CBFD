#!/usr/bin/env python3
"""Count C functions without retail word guards by owner and symbol."""
import csv
from pathlib import Path

GAME = Path(__file__).resolve().parents[1] / "conker"


def main():
    with (GAME / "progress.csv").open(newline="") as stream:
        rows = [row for row in csv.DictReader(stream) if row["language"] == "c"]
    owners = {(row["filename"], row["function"]) for row in rows}
    if len(owners) != len(rows):
        raise ValueError("Duplicate C owner and function pair")
    guards = set()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            guards.add((row["filename"], row["function"]))
    if guards - owners:
        raise ValueError(f"Unknown guard owners: {sorted(guards - owners)}")
    print("| Section | C without word guards | Guarded C |")
    print("| --- | ---: | ---: |")
    for section in ("total", "init", "game", "debugger"):
        group = {(r["filename"], r["function"]) for r in rows
                 if section == "total" or r["section"] == section}
        direct = len(group - guards)
        print(f"| {section.title()} | {direct:,} / {len(group):,} ({direct / len(group):.2%}) | {len(group & guards):,} |")
    target = (4 * len(rows) + 4) // 5
    print(f"80% target {target:,}, remaining {max(0, target - len(owners - guards)):,}")


if __name__ == "__main__":
    main()
