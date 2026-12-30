"""Check the README guard counts against US progress and the word patch list."""
import argparse
import csv
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_optional_bool, parse_optional_word, parse_relocation_spec


def modifies(row):
    return (parse_optional_bool(row["omit"])
            or parse_optional_word(row["insert_after"]) is not None
            or int(row["expected"], 0) != int(row["replacement"], 0)
            or parse_relocation_spec(row["expected_relocations"])
            != parse_relocation_spec(row["replacement_relocations"]))


def share(value, count, *, show_count=False):
    if not count:
        count_label = " / 0" if show_count else ""
        return f"`[----------------]` 0{count_label} (0.00%)"
    filled, remainder = divmod(16 * value, count)
    bar = "#" * filled + ("+" if remainder else "")
    count_label = f" / {count:,}" if show_count else ""
    return f"`[{bar:-<16}]` {value:,}{count_label} ({value/count:.2%})"


def counts():
    with (ROOT / "conker/progress.csv").open(newline="") as stream:
        owners = {(r["filename"], r["function"]): r["section"]
                  for r in csv.DictReader(stream)
                  if r["version"] == "us" and r["language"] == "c"}
    guarded = set()
    rows, edits = Counter(), Counter()
    with (ROOT / "conker/retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            key = row["filename"], row["function"]
            section = owners[key]
            guarded.add(key)
            rows[section] += 1
            edits[section] += modifies(row)

    for section in ("total", "init", "game", "debugger"):
        keys = {k for k in owners if section == "total" or owners[k] == section}
        count = len(keys)
        free = len(keys - guarded)
        total = sum(rows.values()) if section == "total" else rows[section]
        changed = sum(edits.values()) if section == "total" else edits[section]
        yield section.title(), count, count - free, total, changed


def summary(lines, stats):
    # Preserve the linked-match measurements from the separate ELF audit.
    heading = "| Section | Byte-exact |"
    column = "Guarded / converted"
    if not lines[0].startswith(heading) or len(lines) != len(stats) + 2:
        raise ValueError("Unexpected byte-exact table")
    headers = [cell.strip() for cell in lines[0].split("|")]
    if headers[-3:] != ["Address drift", "Still different", ""] or headers[3:-3] not in (
        [], [column], [column, "Guard rows"]
    ):
        raise ValueError("Unexpected guard columns")
    cells = [("Section", column, "Guard rows"), ("---", "---:", "---:")]
    cells.extend((name, share(guarded, count, show_count=True), f"{rows:,}")
                 for name, count, guarded, rows, _ in stats)
    for line, (name, cell, rows) in zip(lines, cells):
        parts = line.split("|")
        if len(parts) != len(headers) or parts[1].strip() != name:
            raise ValueError(f"Unexpected byte-exact row for {name}")
        parts[3:-3] = [f" {cell} ", f" {rows} "]
        yield "|".join(parts)


def conversion(lines, stats):
    heading = "| Section | Converted functions | Converted bytes |"
    column = " Guard rows (% of all rows) |"
    if len(lines) != len(stats) + 2 or lines[0] not in (heading, heading + column):
        raise ValueError("Unexpected conversion table")
    cells = [("Section", column), ("---", " ---: |")]
    cells.extend((name, f" {share(total, stats[0][3])} |")
                 for name, _, _, total, _ in stats)
    for line, (name, value) in zip(lines, cells):
        parts = line.split("|")
        if len(parts) != len(lines[0].split("|")) or parts[1].strip() != name:
            raise ValueError(f"Unexpected conversion row for {name}")
        yield "|".join(parts[:4]) + "|" + value


def details(stats):
    yield "| Section | Guard-free matches | Modifying / guard rows | Check only |"
    yield "| --- | ---: | ---: | ---: |"
    for name, count, guarded, total, changed in stats:
        yield (f"| {name} | {share(count-guarded, count)} | "
               f"{share(changed, total, show_count=True)} | {share(total-changed, total)} |")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="update the guard columns and guard table")
    args = parser.parse_args()
    path = ROOT / "README.md"
    data = path.read_bytes()
    start = data.index(b"| Section | Guard-free matches", data.index(b"### Matching guards"))
    newline = b"\r\n" if b"\r\n" in data else b"\n"
    end = data.index(newline * 2, start)
    first = data.index(b"| Section | Byte-exact |", data.index(b"## Status"))
    last = data.index(newline * 2, first)
    stats = list(counts())
    begin = data.index(b"| Section | Converted functions |", data.index(b"## Status"))
    end_conversion = data.index(newline * 2, begin)
    rows = newline.join(line.encode() for line in conversion(data[begin:end_conversion].decode().splitlines(), stats))
    print(rows.decode())
    top = newline.join(line.encode() for line in summary(data[first:last].decode().splitlines(), stats))
    bottom = newline.join(line.encode() for line in details(stats))
    print(top.decode())
    print(bottom.decode())
    if rows != data[begin:end_conversion] or top != data[first:last] or bottom != data[start:end]:
        if not args.write:
            sys.exit("README guard counts differ. Review the tables and rerun with --write.")
        path.write_bytes(data[:begin] + rows + data[end_conversion:first] + top
                         + data[last:start] + bottom + data[end:])
