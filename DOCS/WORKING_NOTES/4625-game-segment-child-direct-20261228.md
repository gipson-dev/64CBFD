# Game segment child direct match - 2026-12-28

[createSegmentChild](../../conker/src/game/segment_child.c#L34) (func_151C8FCC) now emits all 115 retail words. Assigning weight1 immediately after the two widths and setting the four color bytes in RGBA order recovers the original green, blue and alpha temporary registers. This removes the last six guards from [Note 4624](4624-game-segment-child-20261228.md). The 240-byte frame, eight relocation sites, constant binding and compiler flags stay unchanged.

## Verification

Run [verify-segment-child.py](../../scripts/verify-segment-child.py) in the project WSL environment. Tools commit a511510c lets the native fixture take current declarations. Importing the verifier and generating its fixture passed with reads of the Note 2794 private packet denied. The default archive replay still emits the same fixture SHA-256. All pinned task files passed their hash checks.

- Fresh IDO output matched the fitted body without word substitutions. The main and marker tint objects retained their text, symbols, relocations and constant pools. The full caller containing both calls and the linked constructor matched the prepared image.
- The guest oracle passed 2,752 cases and 48 stack-tail mutations including the original 100-byte transfer. The native fixture checked initialized fields for 2,752 cases per optimization level (-O0, -O2, -O3). Five negative controls returned their specific expected errors. The lower allocator was modeled. No gameplay test ran.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,212 to 83,206 rows across 977 guarded functions (921 Game, 55 Init and one Debugger). Functions without guards rise to 4,325 of 5,246 Game (82.44%) and 4,942 of 5,919 overall (83.49%).
