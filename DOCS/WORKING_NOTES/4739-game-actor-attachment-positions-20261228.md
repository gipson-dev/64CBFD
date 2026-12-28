# Game actor attachment positions - 2026-12-28

[updateActorAttachmentPositions](../../conker/src/game/generated_58F80.c#L1700) (func_1502F3C8) now emits 43 of 50 words directly with the retail 48-byte frame. Seven guards remain, down from 16 in [Note 1010](1010-game-actor-reference-coordinate-phase-match-20261005.md).

The indexed scan stops at D_800D121C. Only the first 25 actors are scanned, but references can target the reserved 26th record. Reload both Y and the bound after the transform because it can change either field. A six-guard trial reversed the two reads and failed the external event comparison. Reading Y first preserves the retail trace. The remaining guards rotate three high address loads and their symbolic bindings, use f0 for the bound instead of f12 and swap the loop comparison operands.

[Regression](../../scripts/verify-actor-attachment-positions.py) checks raw and fitted words, all guards and three relocation layouts. Guest tests exercise every reference byte, joint extension, NaNs, signed zero, changing eligibility, the transform's zero-table path and 300 connected caller cases. The native mock uses one actor array with the end symbol at slot 25. Each of -O0, -O2 and -O3 passed 82,944 full-record cases and rejected two controls. Out-of-range reference bytes are guest address checks only.

Against 8bf848f01 the other 37 raw routines retained bytes and bindings under both owner profiles. Independent linking and production preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 813 native names and seven effect definitions. All 5,919 linked functions match with zero drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
