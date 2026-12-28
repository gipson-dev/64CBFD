# Game randomized velocity direct match - 2026-12-28

[createRandomizedVelocityEffect](../../conker/src/game/generated_1D92F0.c#L1188) (func_151AE984) now emits all 76 words directly. The seven opening guards from [Note 4495](4495-game-randomized-velocity-effect-20261227.md) are removed. Using 0.1030000076f in the IDO build places the scale load at +4 and +16. Make binds the primary literal pool to D_800A9D8C and checks its 0x3DD2F1AB value, padding and relocations. Native builds keep the named global. The 104-byte frame, four random draws and effect call are unchanged.

## Verification

The first concurrent test pass read the ELF during relinking and was discarded. All three commands passed after linking and SHA-256 comparison with the previous ELF.

- python3 -B scripts/verify-150c01dc-impact.py verified the literal at ROM 0x24E84C, all 11 bindings and the full linked slot at 0x1DBE34. Existing unrelated pointer conversion warnings remain.
- python3 -B -m unittest tools.tests.test_game_randomized_effect_constructor_current (tools c3da4c7a) checked raw and fitted code for 216 guest cases and 96 caller-window cases each. The native harness passed 216 cases and detected 12 mutations per profile at -O0, -O2 and -O3. Helpers were modeled.
- python3 -B scripts/verify-random-effect-router.py passed 240 synthetic and 224 retail-threshold guest cases, three native profiles and two negative controls. No gameplay test ran.
- All 31 other primary functions retained their instructions and relocations.
- The private fitted object was byte-identical to the previous object. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,206 to 83,199 rows across 976 guarded functions (920 Game, 55 Init and one Debugger). Functions without guards rise to 4,326 of 5,246 Game (82.46%) and 4,943 of 5,919 overall (83.51%).
