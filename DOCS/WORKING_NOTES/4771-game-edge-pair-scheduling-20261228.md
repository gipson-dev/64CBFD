# Game edge pair scheduling - 2026-12-28

[emitTransformedEdgePair](../../conker/src/game/generated_E8C10.c#L726)
(func_150BD740) now emits 129 of 133 words and all 13 relocations
directly. Grouping the input and output initializers with the actor gate
preserves the evaluation order and puts the first and third input addresses
in their retail positions. This removes two of the six guards from
[Note 4608](4608-game-transformed-edge-pair-20261227.md).

Four guards remain at offsets 0x4C, 0x60, 0x64 and 0x68. The end of the
third array and start of the second share SP+0xD8. IDO copies the address
from s7 to s4. Retail forms it twice and schedules the other two output
pointers around those instructions. None of these four words has a relocation.

## Verification

The [installed verifier](../../scripts/verify-transformed-edge-pair.py)
requires identical relocation maps and exactly those four word differences.
All 552 guest cases and 282 SDK32 cases per optimization level (O0, O2, O3)
passed with modeled callbacks. This check covers no live gameplay.

The seven other raw definitions stayed unchanged. The fitted object and
independently linked ELF matched the baseline. Production preserved
1,475 objects, 20,292 symbols, the map, binary and progress CSV.
All 837 native names, 132 retained assembly entries and 5,919 linked
matches passed verification. The complete US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
