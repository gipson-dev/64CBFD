# Game actor sine selector

[selectActorBySineScore](../../conker/src/game/generated_B3020.c#L1979) (func_15089F9C) chooses the first eligible actor with the highest distance-weighted sine score. The state cursor advances once per slot, including skipped actors. The count, active mask and state array come from the initial context. The eligibility check still reads the current context. The strict comparison preserves the first winner on tied scores.

## Compiler output and guard accounting

Declaring the slot offset before the selected index, initializing the loop counter before testing the count and advancing the state cursor explicitly improve the saved register assignments. Comparing the raw instruction words by position and counting the two excess words gives 69 differences, down from 77 in [Note 1595](1595-actor-sine-selector-saved-lifetime-match-20261019.md).

The compiler still emits 138 words with a 128-byte frame. The fitted routine has 136 words with a 112-byte frame. Of the previous 138 rows, 23 modifying rows and 89 check-only rows were removed. The remaining 26 rows replace 22 words, omit three and insert one. The selector retains all 19 bindings. The separately run verifier checks both full instruction digests and replays every row and relocation.

The compiler saves the coefficient address in the frame pointer register and spills the active mask across the sine call. Retail keeps the mask in that register and forms the coefficient address on the eligible path. Reducing just the frame size lets the mask overwrite the caller's word at sp+4 even though the returned actor index still matches. The negative test reproduced this corruption. Keep the frame, mask and coefficient changes together.

## Verification

Run `python3 -B scripts/verify-actor-sine-selector.py` in WSL after building US. The raw, fitted and US routines passed 210 comparisons over 105 fixtures. Only the fitted and US versions are expected to have identical private frames. These agreed at 1,192 interrupted memory accesses and in 88 runs with the real 104-word sine routine. The returning caller window at 0x1509E4B8 passed 30 runs.

The 32-bit native harness passed all 105 fixtures at O0, O2 and O2 with UBSan. Seven mutations were detected, including a stationary state cursor and use of a changed context for the state array. The tests do not establish gameplay behavior or hardware floating-point exception behavior.

The private build reproduced the complete 73-function object and ELF. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without address drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
