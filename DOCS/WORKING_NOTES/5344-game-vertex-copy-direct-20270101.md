# Direct object position copy

[copyObjectPositionToVertex](../../conker/src/game_16DC80.c#L296)
(func_1514143C) checks the vertex pointer at object offset 0x154 and
copies the three position components only when that pointer is present.
Each store can overlap the pointer slot, so the code reads it again before
the next component.

Moving the block calculation inside the conditional and separating it from
the slot calculation with two jumps recovers the retail memory access order.
IDO folds both jumps. The existing profile emits all 15 words directly
without relocations. This retires the five substitutions from
[Note 4418](4418-game-embedded-vertex-copy-guards-20261226.md).

## Verification

[The verifier](../../scripts/verify-game-embedded-vertex-copy.py) requires
zero ledger rows and compares raw IDO, the fitted object, the ELF slot and
the retail bytes. It checks the callback entry at US offset 0x22E82C.
Both guest streams now have to match the same access order, including the
first destination reload before the X coordinate load. Each passed 144
cases covering null, separate and overlapping destinations at two timing
phases. Native -O0, -O2 and -O3 each passed 65,536 null and non-null pairs.

The private link matched the binary and ELF. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV. The
linked recount is 5,919/5,919. The complete 67,108,864-byte US ROM matched
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The independent clean
build remains open.
