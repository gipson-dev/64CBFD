# Separate actor dimension radius transfers - 2026-12-20

Tools `2315d390` assigns integer 90 to the floating base-radius slot and 90.0f to the expanded radius in four paths of `func_1507C3E0`. IDO emits two transfers to distinct floating-point registers from the same constant. The first register is stored at sp+0x98 in the branch delay slot. The test now checks those sequences beginning at words 131, 192, 199 and 237. The load of D_8009B688 moved to retail words 196 and 197.

This removes early height writes from the water and 0x25/0x2E paths and removes base-radius reloads from subtype 0x36 and the 250-height alternative for 0x53. A 127-word-match variant kept an extra height write and a base-radius reload. The committed trial matches 126 words while recovering all four transfer sequences.

Both tests in [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed, including the [caller checks](3478-game-dimension-call-sites-20261220.md). Both native optimization levels matched all 49,152 output bytes and all four controls detected differences. The draft retains 45 aligned branches, all 122 table entries and a 160-byte frame. The remaining 191 body differences include register choices and the output epilogue.

A static Game slot scan found ten functions containing an sp-relative ra store without a detected link instruction. Only this slot also stored f20 with sdc1. That observation does not establish why the retail compiler saved the registers. No production matching credit.
