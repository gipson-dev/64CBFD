"""Check the README guard table against US progress and the word patch list."""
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


def share(value, count):
    if not count:
        return "`[----------------]` 0 (0.00%)"
    filled, remainder = divmod(16 * value, count)
    bar = "#" * filled + ("+" if remainder else "")
    return f"`[{bar:-<16}]` {value:,} ({value/count:.2%})"


def table():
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

    yield "| Section | Guard-free matches | Guarded functions | Guard rows (% of all rows) | Modifying | Check only |"
    yield "| --- | ---: | ---: | ---: | ---: | ---: |"
    for section in ("total", "init", "game", "debugger"):
        keys = {k for k in owners if section == "total" or owners[k] == section}
        count = len(keys)
        free = len(keys - guarded)
        total = sum(rows.values()) if section == "total" else rows[section]
        changed = sum(edits.values()) if section == "total" else edits[section]
        yield (f"| {section.title()} | {share(free, count)} | {share(count-free, count)} "
               f"| {share(total, sum(rows.values()))} | {changed:,} | {total-changed:,} |")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="replace only the guard table")
    args = parser.parse_args()
    path = ROOT / "README.md"
    data = path.read_bytes()
    start = data.index(b"| Section | Guard-free matches", data.index(b"### Matching guards"))
    newline = b"\r\n" if b"\r\n" in data else b"\n"
    end = data.index(newline * 2, start)
    output = newline.join(line.encode() for line in table())
    print(output.decode())
    if output != data[start:end]:
        if not args.write:
            sys.exit("README guard counts differ. Review the table and rerun with --write.")
        path.write_bytes(data[:start] + output + data[end:])
