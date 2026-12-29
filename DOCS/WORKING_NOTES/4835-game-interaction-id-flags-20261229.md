# Game interaction ID flags

[applyInteractionIdFlags](../../conker/src/game/generated_68C70.c#L30) (func_1503B840) examines the unsigned ID at +0x84 only in interaction state one. The first three priority IDs set bit 1. Two scalar IDs and 88 general entries set bit 0. Existing flags survive. The [caller](../../conker/src/game_83300.c#L4408) clears the flags at +0x2FB before classification and calls func_15039CC8 afterward.

Grouping the end pointer, ID and cursor assignments in one comma expression preserves their order and moves the ID load to +0x1C. IDO now emits 67 of 71 words with matching relocation sites and bindings. Four guards at +0x08, +0x10, +0x14 and +0x18 still exchange the cursor and end address register pairs. Reordering assignments and varying the loop form and ID type did not improve on four differences.

## Verification

Run `python3 -B scripts/verify-interaction-id-flags.py` in WSL after building US. The [verifier](../../scripts/verify-interaction-id-flags.py) checks the full source file against the fitted object and compares the fitted slot against retail. The raw, fitted and retail code passed 816 guest cases with memory and access checks. Native 32-bit tests covered all unsigned 16-bit IDs across two datasets at -O0, -O2 and -O3, including priority overlaps and caller simulations. Gameplay was not tested.

The independently fitted five-function object and linked ELF matched the baseline. Production Make preserved the plan, all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The Debugger float display regression passed 6,144 cases per stream. Removing either guard alone still fails for the smallest positive subnormal or negative zero.
