# 3150. Material countdown

On 2026-12-16, `func_150C73E0` replaced the zero-return placeholder in `conker/src/game/generated_F4890.c`. All 656 bytes match at `0x150C73E0`. The production count reached **5,114 / 5,527 (92.53%)** overall and **4,441 / 4,854 (91.49%)** in Game. All 413 differences remain in Game, with zero address drift. Another **137** matches reach the 95% threshold of 5,251.

## Callback and state changes

The original `func_15030468` reads the record byte at offset 7 and calls `D_800841C0[8]` at `0x15030598` for this callback. The pointer at `0x800841E0` is the only aligned entry address in the ROM. The table matches all 108 bytes. The production dispatcher still differs in 403 of 419 words, so the caller tests use the original instructions. This recovery gives the dispatcher no credit.

The callback takes the state record and owner, then returns zero. With a zero countdown it selects mode 12 and clears the active flag when needed, leaving the stored intensity alone. Otherwise it computes intensity before subtracting the elapsed ticks and clamping the countdown to zero.

| Ticks on entry | Intensity calculation |
| --- | --- |
| 1–59 | A random bit gates a ramp to one quarter. |
| 60–299 | A linear ramp rises from one quarter toward one. |
| 300–329 | Add one quarter, wrapping to one quarter above the three-quarter threshold. |
| 330 or more | Move one tenth of the remaining distance toward one. |

A nonzero intensity selects mode 2. Entry into that mode requests one of eight sound IDs. The owner flag at `+0x2E4` controls whether to send event 64 or 65 in group 17. The stored intensity is truncated after multiplication by 255.

## Verification

- IDO emitted 161 instructions with a 40-byte frame. Three alignment words completed the slot. The spelling `.25f` in the wrap case keeps IDO from sharing the same constant register across branches. The standard Makefile and all existing word patches stayed unchanged.
- The raw object, padded object and separately assembled reference agreed across five placements and 15 links. Ten relocation sites cover six helper calls and two address pairs.
- Each object passed 208 direct cases and 28 original dispatcher cases with simulated helpers. Native C passed 72 cases at each of `-O0` and `-O2`. All 28 selected mutations were detected.
- Both isolated and installed suites passed 332 tests. The tools comparison fingerprinted 11,416 prior files. The independent reference link and complete predicted ELF matched both builds. Of 533 changed bytes, 477 were code and 56 were metadata. Four symbol records moved without changing their addresses. Only the callback size changed. The other 1,454 objects and all 189,088 protected bytes stayed fixed.
- The sampled PC-port scene contains empty definitions for the callback, dispatcher and helpers. The active port build and gameplay remain unverified. No port files, Release artifacts or saves changed.

The production ELF SHA-256 is `5c975b7705a5f65e00d8e28c7013f5179868a2dd2e59b32c94e370e4cbfab458`. The private archive SHA-256 is `d7b4302f38197be72997c7de7ee1d7f7fb6358383f9eda9e42ade1cf86cd27f2`.

## Next

Verify the three color channels and phase updates in `func_150D2450`. This next candidate has no matching credit in the totals above.
