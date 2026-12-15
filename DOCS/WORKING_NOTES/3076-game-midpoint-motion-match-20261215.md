# 3076. Per-tick motion integration in `func_1514BF9C`

2026-12-15 · Game · `generated_176A00.c` · N437

The installed function matches the 175-word retail slot at `0x1514BF9C` through `0x1514C257`. The compiler emits all 175 instructions. Of these, 164 stay in place and 11 move within the same scheduling window. The frame is 48 bytes.

## Behavior and callers

The old body returned zero. Both retail callers pass an actor pointer in `a0`, ignore the return register and return one after a second operation. The recovered interface is `void func_1514BF9C(u8 *actor)`. The two calls at `0x1514C264` and `0x1514C294` belong to `func_1514C258` and `func_1514C288`. Explicit pointer casts leave both wrappers byte-identical. The integrator itself makes no calls.

1. Snapshot all three velocity components at actor offset `0x148`. Multiply each by the damping factor at `0x158` once per tick in `D_800BE9E4`. Retail groups four iterations at a time.
2. Apply the vertical acceleration at `0x154` using `D_800BE9A4`. Zero ticks skip the damping loop but still reach this update.
3. Scale the difference from the original velocity by `D_800BE9A8`. For each position component at `0x34`, `0x38` and `0x3C`, add the original velocity plus half the scaled change times the time step, all multiplied by the time step. Keeping the two globals separate preserves the single-precision evaluation order.

## Matching and verification

- The guard ledger retains all 57,329 prior rows. The 11 additions cover zero-based words 120–130. A multiset comparison of instruction and relocation pairs verifies the permutation. Five rows carry a relocation on one or both sides. No words are inserted or omitted.
- The radial burst constant pool at `D_800A57B0` keeps its seven floats and four padding bytes. Requalifying the raw object changed only this function’s manifest entry. The checker counts all 36 functions and the other 35 in the translation unit. The previous object, a changed instruction, a changed literal and a changed padding byte each failed verification.
- `tools/tests/test_game_midpoint_motion.py` checks 240 finite cases against both the raw and retail MIPS instructions, including write order and coverage of every instruction. The native 32-bit harness runs 480 calls through the two C wrappers with instrumented follow-up functions.
- All 45 focused tests passed on the completed private build and again on the installed build. An earlier run overlapped linking and reported three ELF lookup errors. The complete rerun used the finished image. Both project-tools checks passed and 11,344 unchanged helper and fixture files were checked by hash.
- Both padders agreed. Ordinary Make ran one IDO compilation and the six-stage recipe. All 1,454 other linked objects and 5,947 other named function records stayed fixed. The 189,088 protected bytes across 720 owners matched.
- The separate reference link, full-image prediction and installed ELF agree without exclusions. Of 542 changed bytes, 540 belong to the function and 2 to its symbol size. The image did not grow. Seven deliberately altered images failed prediction.

## Checkpoint

The installed recount gives **5,038 / 5,527 (91.15%)** overall and **4,365 / 4,854 (89.93%)** in Game. Init stays at 492 / 492 and Debugger at 181 / 181. There are 489 differences and zero address drift. The 95% threshold is 5,251 matches, leaving 213.

| Evidence | SHA-256 |
| --- | --- |
| Installed ELF | `d0dcb19333c57aa751ac72a726529c0327583edca8e2a78f9dc8c230feec7b64` |
| Private verification archive | `69fba60fd72f1ce2bb75e053815d8e05f5abbb95aa21d11ba1442c77fd3094e2` |

The sampled PC-port generated source still contains empty bodies for the integrator and its two callers. Active host build provenance remains unverified. No host files, Release artifacts or saves changed. These checks cover N64 code and fixtures only.

Next inspect `func_1507FC2C` in `generated_AC030.c` and its caller `func_1507FEA0`. It has no additional matching credit.
