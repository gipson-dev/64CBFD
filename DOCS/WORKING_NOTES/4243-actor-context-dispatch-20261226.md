# Actor context dispatch

The camera and motion callers still pass three coordinates, the actor pointer, a first-pass mode and a second-pass flag. The signed return of `dispatchActorContexts` (`func_15044380`) contains only the sum from the descending pass. The forward pass visits contexts 0 through 2. The routine resets the active context to zero before restoring the byte saved after actor preparation.

Declaring the unsigned contribution before switching contexts and assigning it only after the eligibility check restores the saved-register order. The unsigned total wraps at 32 bits and converts back to the original return type once. This removes the [15 previous guards](1018-game-actor-context-dispatcher-byte-match-20261005.md). All 107 words and 20 relocation sites match directly with the 104-byte frame.

## Verification

- `python3 -B scripts/verify-actor-context-dispatch.py` checks raw IDO output against the production object and binds it against the actual ELF and retail bytes at ROM offset 0x71830.
- The script reuses the historical dispatcher's behavioral assertions. The historical source and guard assertions in the tools repository describe the earlier guarded revision. All 107 instructions ran across 6,144 gate cases and 40 helper mutation cases, including changes to the context byte, enable table, flags and limits.
- The 32-bit native harness checks call order, mode, state, context restoration and wrapping totals with modeled helpers. It passed 1,024 combinations each at -O0, -O2 and -O3. Four deliberately changed versions failed as expected. The helper implementations and gameplay remain outside this test.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,994 of 5,246 direct matches (76.13%). Overall, 4,596 of 5,919 match directly (77.65%). The remaining 1,323 guarded functions use 93,124 rows.
