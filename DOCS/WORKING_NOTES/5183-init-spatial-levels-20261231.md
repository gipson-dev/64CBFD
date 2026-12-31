# Init spatial channel levels - 2026-12-31

[updateSpatialChannelLevels](../../conker/src/init_B1B0.c#L360)
(func_1000BCBC) is slot 33 of D_8002B07C. Zero state initializes the
channel group and returns 1. In mode 0x13 the callback applies a radial
fade to mask 3 and a height-dependent level to mask 4. Flag 0x4041
forces the latter level to zero. The callback returns the input state
after initialization, even when it writes a new level.

Narrowing before each integer bias preserves the low byte. Reusing
the X argument for the height threshold, subtracting before the
comparison and keeping scaled depth separate recovered IDO's floating
register allocation. All 169 words and 20 relocations match directly.
The other 49 raw functions and the entire fitted object are unchanged.

## Verification

The [verifier](../../scripts/verify-init-spatial-levels.py) binds the
raw function to the ROM, checks the dispatch code, pointer and constants,
and runs 1,280 dispatch cases with modeled helper calls. SDK32 replay
passed at -O0, -O2 and -O3 and rejected changes to the flag selector,
radial bias and state comparison. No gameplay or hardware test was run.

Production preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions match with zero address drift. The ledger has
66,532 modifying rows and 2,704 checks. The 67,108,864-byte US ROM matched
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
