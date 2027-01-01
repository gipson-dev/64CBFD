"""Describe US functions with one or two guard rows. Run after a production build.

The raw side comes from the ledger. Check the replacement sites in the fitted
object and show the surrounding linked instructions from the production ELF.
"""
import csv
from collections import defaultdict
import struct
import sys

from capstone import Cs, CS_ARCH_MIPS, CS_MODE_BIG_ENDIAN, CS_MODE_MIPS64
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

sys.path.insert(0, str(GAME.parent / "tools"))
from rank_guards import classify, signature

DECODER = Cs(CS_ARCH_MIPS, CS_MODE_MIPS64 | CS_MODE_BIG_ENDIAN)


def instruction(data, offset, address):
    decoded, = DECODER.disasm(data[offset:offset + 4], address + offset)
    return (decoded.mnemonic + " " + decoded.op_str).strip()


def describe(row, raw_offset, offset, fitted, bindings, address):
    old, old_refs = signature(row, "expected")
    new, new_refs = signature(row, "replacement")

    def text(word, refs, pos):
        assembly = instruction(word.to_bytes(4, "big"), 0, address + pos)
        return assembly + "".join(f" [{kind}:{name}]" for kind, name in refs or ())

    def check(pos, value, refs):
        assert fitted[pos:pos + 4] == value.to_bytes(4, "big"), (row["function"], pos)
        assert tuple(bindings.get(pos, ())) == (refs or ()), (row["function"], pos)

    if row["omit"] == "true":
        assert not row["insert_after"]
        return "omit " + text(old, old_refs, raw_offset), -4
    check(offset, new, new_refs)
    edits = []
    if (old, old_refs) != (new, new_refs):
        edits.append(text(old, old_refs, raw_offset) + " -> " + text(new, new_refs, offset))
    if row["insert_after"]:
        word, refs = signature(row, "insert_after")
        check(offset + 4, word, refs)
        edits.append("insert " + text(word, refs, offset + 4))
        return " and ".join(edits), 4
    return " and ".join(edits) or "check only", 0


def report():
    with (GAME / "progress.csv").open(newline="") as stream:
        owners = {(r["filename"], r["function"]): r for r in csv.DictReader(stream)
                  if r["language"] == "c" and r["version"] == "us"}
    groups = defaultdict(list)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            groups[row["filename"], row["function"]].append(row)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    for key, rows in groups.items():
        if len(rows) > 2:
            continue
        unit, name = key
        owner = owners[key]
        kind, _, span = classify(rows)
        address = int(owner["offset"], 0)
        size = int(owner["length"], 0)
        assert symbols[name] == address
        start = elf_slot_offset(elf, address, size)
        slot = elf[start:start + size]
        folder = GAME / "build/src"
        if unit.startswith("generated_"):
            folder /= "game"
        fitted, bindings = payload(folder / (unit + ".c.o"), name)
        assert 0 <= size - len(fitted) <= 12 and not any(slot[len(fitted):]), (name, size, len(fitted))
        # Slot alignment can extend beyond the symbol. Require zero padding above.
        words = bound_blob(fitted, bindings, symbols, elf_order=True)
        assert struct.pack(f">{len(words)}I", *words) == slot[:len(fitted)], name
        shift = 0
        sites, changes, context = [], [], []
        for row in sorted(rows, key=lambda r: int(r["offset"], 0)):
            raw_offset = int(row["offset"], 0)
            offset = raw_offset + shift
            edit, change = describe(row, raw_offset, offset, fitted, bindings, address)
            shift += change
            sites.append(hex(raw_offset))
            changes.append(edit)
            end = min(size, offset + 8 + max(0, change))
            context.append(" / ".join(instruction(slot, q, address)
                                      for q in range(max(0, offset - 4), end, 4)))
        yield (kind, len(rows), span, size // 4, unit, name, " ".join(sites),
               " | ".join(changes), " | ".join(context))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    results = sorted(report())
    writer = csv.writer(sys.stdout, lineterminator="\n")
    writer.writerow("class rows span_words slot_words owner function raw_offsets raw_to_fitted linked_context".split())
    writer.writerows(results)
