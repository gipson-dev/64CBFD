#!/usr/bin/env python3
"""Rank guard-free references by instruction order, independent of register allocation.

Shortlist five functions by shared five-opcode sequences, then compare their
whole sequences. Scores are heuristic and do not imply semantic equivalence.
"""
from collections import Counter, defaultdict
import csv
from difflib import SequenceMatcher
from pathlib import Path
import runpy
import sys

references = runpy.run_path(str(Path(__file__).with_name("find-guard-references.py")))


def operation(word):
    opcode = word >> 26
    if opcode == 0:
        return 0 if word == 0 else 64 + (word & 63)
    if opcode in (16, 17, 18):
        kind = word >> 21 & 31
        detail = word & 63 if kind >= 16 else word >> 16 & 31 if kind == 8 else 0
        return opcode, kind, detail
    if opcode == 1:
        return opcode, word >> 16 & 31
    return opcode


def rank(slots, edits):
    sequences = {key: tuple(map(operation, words)) for key, words in slots.items()}
    grams = {key: Counter(zip(v, v[1:], v[2:], v[3:], v[4:])) for key, v in sequences.items()}
    index = defaultdict(list)
    for key, counts in grams.items():
        if key not in edits:
            for group, count in counts.items():
                index[group].append((key, count))
    for key in edits:
        target = sequences[key]
        scores = Counter()
        for group, count in grams[key].items():
            for ref, other in index[group]:
                if len(target) <= 2 * len(sequences[ref]) <= 4 * len(target):
                    scores[ref] += min(count, other)
        def priority(ref):
            total = len(target) + len(sequences[ref]) - 8
            return -scores[ref] / total, ref
        candidates = []
        for ref in sorted(scores, key=priority)[:5]:
            example = sequences[ref]
            blocks = SequenceMatcher(None, target, example, autojunk=False).get_matching_blocks()
            hit = sum(b.size for b in blocks)
            candidates.append((-2 * hit / (len(target) + len(example)), -max(b.size for b in blocks), ref))
        if candidates:
            score, longest, ref = min(candidates)
            yield (round(-score * 100, 2), key[1], key[0], len(edits[key]), len(target),
                   ref[1], ref[0], len(sequences[ref]), -longest)


if __name__ == "__main__":
    slots, edits, _ = references["load"]()
    rows = sorted(rank(slots, edits), key=lambda r: (-r[0], r[3], r[1]))
    out = csv.writer(sys.stdout, lineterminator="\n")
    out.writerow("score_percent target unit guards words reference reference_unit reference_words longest_span".split())
    out.writerows(rows)
