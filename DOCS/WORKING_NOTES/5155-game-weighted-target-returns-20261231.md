# Game weighted target returns

[selectWeightedTarget](../../conker/src/game/generated_B3020.c#L2681)
(`func_1508B9BC`) now compiles to the full 153-word slot. The previous
[151-word version](4845-game-weighted-target-20261229.md) needed a nop
and a zero return assignment inserted after compilation.

Separate exit labels keep the selected distance and fallback score stores
on distinct return paths in IDO. The branch at word 110 and the distance
store and return sequence now match directly. Four guards still reorder
the actor table address and stride calculations at words 112 through 115.
This leaves 149 direct words, no insertions and no omissions. The function
remains guarded.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-weighted-target.py` under WSL.
The verifier checks the raw digest, all four replacements, 16 relocation
sites and the complete ELF and US ROM slot. It rejects additional rows,
insertions and omissions.

- The raw, fitted and retail bodies agreed in 214 comparisons over 107
  fixtures with two stack alignments. The model reached 149 of 153 retail
  words. The fitted and retail runs agreed at 1,060 interrupted memory
  accesses. The two preparation helpers were modeled.
- The caller window passed 27 runs. An alias case verified that publishing
  the selected index precedes a fresh context load for the distance store.
- SDK32 passed 107 fixtures each at O0, O2 and O2 with UBSan. All eight
  negative controls were detected.

The private object matched the existing production object. The production
rebuild preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked C functions match with zero drift. The US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
