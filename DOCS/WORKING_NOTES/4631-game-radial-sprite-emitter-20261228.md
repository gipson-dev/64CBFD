# Game radial sprite emitter - 2026-12-28

[emitRadialSprite](../../conker/src/game/generated_1E6B40.c#L48) (func_151B9690) now emits 179 of 181 words directly with the retail 144-byte frame and 11 bindings. This removes 44 of the 46 guards in [Note 3334](3334-game-radial-sprite-emitter-match-20261219.md).

Use the degree-to-radian literal at D_800AA580 (US image +0x24F040, bits 0x3C8EFA35). Make checks the literal and references at +64 and +88. Snapshot speed before the second random draw, then add the centered random component. Compute both horizontal offsets before incrementing Y. Center the vertical draw before adding the signed low halfword of the vertical base. The original Y still supplies the packed settings.

The remaining guards at +0xAC and +0xE8 move the speed save and reload from sp+0x38 to the expired radians slot at sp+0x24. This function remains guarded.

## Verification

Run [verify-radial-sprite-emitter.py](../../scripts/verify-radial-sprite-emitter.py) in WSL after building the US image.

- The fresh compiler output differs only at those two offsets. The three other compact bodies and bindings stayed unchanged. The verifier checks both call sites in func_151B9CB0 and the linked caller against the US code image.
- The guest test compared the raw and original calls and 47 defined bytes of each 56-byte packet over 1,024 cases, including both vertical argument patterns. Eight incoming speed changes at the second draw preserved the previous snapshot. Nine unspecified bytes were excluded.
- Native 32-bit testing passed the same 1,024 packets at -O0, -O2 and -O3 with trapping UBSan. Four -O2 mutations were detected. Randomness, trigonometry and packet submission were modeled. No gameplay or hardware test ran.
- Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,159 to 83,115 rows across 973 guarded functions (917 Game, 55 Init and one Debugger). Functions without guards remain at 4,329 of 5,246 Game (82.52%) and 4,946 of 5,919 overall (83.56%).
