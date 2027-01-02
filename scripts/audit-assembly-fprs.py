#!/usr/bin/env python3
"""Report possible incoming caller-saved FPR reads on direct N64 o32 paths."""
import csv
from pathlib import Path
import runpy
import sys

audit = runpy.run_path(str(Path(__file__).with_name("audit-assembly-inputs.py")))
VOLATILE = frozenset(range(20))


def regs(reg, pair):
    """FR=0 doublewords span an even/odd pair. Stop on odd pair bases."""
    if pair and reg & 1:
        raise ValueError(reg)
    return {reg, reg+1} if pair else {reg}


def operands(word, fr=0):
    def lanes(reg, pair):
        return regs(reg, pair and fr == 0)

    op, fmt, ft = word >> 26, word >> 21 & 31, word >> 16 & 31
    fs, fd, fn = word >> 11 & 31, word >> 6 & 31, word & 63
    try:
        if op in (49, 53):  # lwc1, ldc1
            return set(), lanes(ft, op == 53)
        if op in (57, 61):  # swc1, sdc1
            return lanes(ft, op == 61), set()
        if op != 17:
            return None if audit["operands"](word) is None else (set(), set())
        if fmt in (0, 1):  # mfc1, dmfc1
            return lanes(fs, fmt == 1), set()
        if fmt in (4, 5):  # mtc1, dmtc1
            return set(), lanes(fs, fmt == 5)
        if fmt in (2, 6, 8):  # FCSR transfers and condition branches
            return set(), set()
        if fmt not in (16, 17, 20, 21):
            return None
        wide = fmt in (17, 21)
        left = lanes(fs, wide)
        if fn in (32, 33, 36, 37):  # cvt.s/d/w/l
            return left, lanes(fd, fn in (33, 37))
        if fmt not in (16, 17):
            return None
        if fn >= 48:  # compare only writes the condition flag
            return left | lanes(ft, wide), set()
        if fn <= 3:
            return left | lanes(ft, wide), lanes(fd, wide)
        if fn <= 7:
            return left, lanes(fd, wide)
        if fn <= 15:  # round, trunc, ceil, floor to long or word
            return left, lanes(fd, fn < 12)
    except ValueError:
        return None
    return None


def by_mode(fr):
    for row in audit["report"](VOLATILE, lambda word: operands(word, fr), {i: f"f{i}" for i in VOLATILE}):
        name, section, size, screen, group, sites, unknown, reason = row
        reads = sites.split(",") if sites else []
        args = [s for s in reads if 12 <= int(s.split(":f")[1]) <= 15]
        other = [s for s in reads if s not in args]
        yield name, section, size, screen, group, ",".join(args), ",".join(other), unknown, reason


def report():
    # The mode is a path assumption. Entering an FR=1-only instruction
    # stops the paired model and leaves the independent model running.
    for paired, separate in zip(by_mode(0), by_mode(1), strict=True):
        if paired[:5] != separate[:5] or paired[-1] != separate[-1]:
            raise ValueError("Different assembly entries between mode scans")
        yield (*paired[:8], *separate[5:8], paired[-1])


if __name__ == "__main__":
    writer = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    writer.writerow("symbol section bytes screen classification fr0_args fr0_other fr0_unknown fr1_args fr1_other fr1_unknown retention_evidence".split())
    writer.writerows(report())
