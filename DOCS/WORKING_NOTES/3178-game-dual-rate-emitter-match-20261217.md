# 3178. Owner-linked dual-rate emitter

2026-12-17 · N544 · Game · `func_150B54A8`

All 199 words of the slot at `0x150B54A8..0x150B57C4` (end exclusive) now match directly from C. This replaces the zero-return placeholder that differed at 183 words. All six functions in [generated_E2880.c](../../conker/src/game/generated_E2880.c) match.

## Lifetime and dispatch

The 54-word creator `func_150B53D0` substitutes 300 for a requested lifetime of −1. It copies a 16-byte payload to record offset `0x28` with the owner pointer, a copy of the owner's ID and two zeroed accumulators. The creator requests effect type 36. The 45-word dispatcher `func_15149264` calls through `D_8008A4E8[36]` at `0x151492B0`. The table entry at `0x8008A578` matches ROM offset `0x22F038`. There are no direct calls to this callback.

An inactive owner, a changed ID at offset `0x3B` or a value of 255 at offset 4 expires the record by setting its signed lifetime to −1. On the live path the callback asks `func_1502EA98` to refresh the color to white. When the previous state is 6 or 7 the helper skips the color writes and still sets the state to 6. Executing that helper exposed an error in the initial test model. The corrected model passed without a change to the candidate.

## Two independent accumulators

Each increment uses a separate random fraction and the current value of `D_800BE9A4`. An accumulator of exactly one does not emit. Each loop subtracts one after the call, retaining the remainder.

| Payload offset | Rate before scaling | Action while above one |
| --- | --- | --- |
| `+0x08` | `0.256f + draw * 0.296f` | Call `func_15107700` with RGB (186, 210, 255), alpha 130–255, heading, pitch, duration and spread. |
| `+0x0C` | `0.209f + draw * 0.18400002f` | Call `func_15107B78` with a fresh heading and pitch. |

The first loop consumes four integer draws followed by one floating draw per emission. The second consumes two integer draws per emission. Separate statements preserve that order. Both loops reload the record's priority and context. The twelve direct call sites resolve to five byte-exact providers.

## Build and verification

The Makefile binds this owner's 16-byte literal pool to `D_8009FC20` at ROM offset `0x2446E0`. Its last word is `0x3E3C6A80`. The shorter spelling `0.184f` produces `0x3E3C6A7F`. The tests include a draw that distinguishes the two values.

IDO emitted a 160-byte frame and 24 relocation sites. Both padders agreed, and 15 GNU links covered five rebases. The patch ledger stayed unchanged. Stale instruction and relocation controls failed as expected. The five neighboring slots retained their existing bytes.

| Check | Result |
| --- | --- |
| Retail and rebuilt guest streams | 1,128 cases each, covering 196 of 199 words. The three unexecuted words are division traps for nonzero constant divisors. |
| Indirect dispatch | 384 cases per stream |
| Interrupted memory accesses | 453 paired checks, including PC and floating-point status |
| Connected color and RNG routines | 768 cases per stream. The two emission callees used argument and side-effect models. |
| Native C | 155 cases at each of `-O0`, `-O2` and `-O3` |
| Mutation controls | 21 guest and 10 native changes detected |
| Regression suites | 426 tests passed in each of the isolated and installed environments |

Ordinary production Make recompiled one owner. The final ELF matched the isolated build and independent prediction with no exclusions. The 587 changed bytes comprise 585 target code bytes and two symbol table bytes for the function size. All 1,454 other objects and 189,088 protected bytes across 720 owners stayed identical. The next dry run requested no compilation. The shared check covered 11,449 unchanged helper and fixture files.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `a5f16b88ad922407e82b4086a3ce0a941f80b82df64c63ed842786c8620a9903` |
| Private qualification archive | `a178552374a1b59f8ca4054b8943ce3903f6aa01f23e602d8e4150827b9e130c` |

The sampled PC port source still has a stub. Its active build provenance and visible behavior remain unverified. The port, frozen Release, saves and separate tools checkout were left alone.

## Progress

The installed recount gives **5,142 / 5,527 (93.03%)** overall and **4,469 / 4,854 (92.07%)** in Game. Init and Debugger remain exact. All 385 differences are in Game, with zero address drift. Another 109 matches reach the 5,251 needed for 95%.

Next, qualify `func_150CF140` in slot 58. Its 209-word slot differs at 199 words. Check owner validity, the ground data forwarded to the effect constructor and the order of the random draws. This screen adds no credit.
