# Game packed event mask - 2026-12-28

[applyMaskedActorCounterEvent](../../conker/src/game_981E0.c#L3659) (func_1507488C) now emits all 26 words and four relocations directly from C. Removed its 22 guards. The dispatch table contains the entry at US ROM offset 0x22B140.

The low bit toggles when the selected actor word intersects the mask. A set result applies the signed high byte to the actor counter modulo 256. Narrowing the adjustment before adding it preserves the low byte and recovers the retail register allocation. This keeps the behavior from [Note 304](304-game-packed-event-mask-and-overflow-repair-20260927.md).

[Regression](../../scripts/verify-packed-event-mask.py) checks 8,192 cases per layout on retail and rebased MIPS and per native profile (-O0, -O2, -O3). Padded storage tests all encoded indices without asserting they occur in gameplay. Three negative controls failed as expected.

Against 17eb9a47e only this raw function changed among 326 in the owner. The warning count stayed at 34. Independent and production builds preserved all 1,475 fitted objects, ELF with 20,292 symbols, map, binary and progress CSV. Verified 810 native symbols and seven effect definitions. All 5,919 linked functions match with zero drift. The 132 assembly entries remain unchanged. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
