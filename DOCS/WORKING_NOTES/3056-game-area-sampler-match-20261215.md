# 3056. Area sampler in `func_151432BC`

On 2026-12-15, N416 replaced the placeholder and its no-argument declaration in `conker/src/game_16EE20.c`. The installed function matches **254 of 254 words** from `0x151432BC` to `0x151436B4` exclusive, starting at US ROM offset `0x17076C`. This is a guarded match. The original recovery is in [Note 1074](1074-game-area-sampler-qualified-recovery-20261006.md).

## Descriptor and calls

The descriptor contains six signed halfwords for the center and extents, a float angle at offset `0x10` and a flag byte at `0x15`. The local 24-byte view avoids changing the shared `struct208` definition. The sampler writes X, Z, top and bottom in that order. The caller passes the bottom pointer at `sp + 0x10`. No caller consumes a return value.

| Low flag bits | Horizontal sample | Vertical interval |
| --- | --- | --- |
| 0 | Random radius along a random heading | Y to Y + height |
| 1 | Same radial sampling | Y − height to Y + height |
| 2 | Two independent samples in a rotated rectangle | Y to Y + height |
| 3 | Center coordinates, no helper calls | Y − height to Y + height |

The lookup at phase zero is cosine. Subtracting 64 gives sine. The rectangular path scales the angle by `D_800A5644`, converts to unsigned and keeps the low byte. The assembly's apparent address `D_7FFFFFC0` joins two immediate operations. One sets the high bit during conversion and the other subtracts a quarter turn. Relinking both forms of the assembly confirmed the interpretation.

## Match and tests

- IDO emits 252 words and the retail 80-byte frame. 144 words agree at their original offsets. After aligning the two missing return-address restores, 239 words agree. The 13 guards adjust three branch displacements, move two final stores before their return branches and save two angle bytes before the quarter-turn subtraction. The two added delay slots reuse the original return-address load. The 396 older owner guards stay intact.
- The complete padded object equals a separate assembly substitution. Both compact stages preserve their other functions and data pools. All 88 final neighbors are unchanged. All 13 stale inputs were rejected, and 25 GNU links across five layouts verified the 14 active bindings.
- Retail, raw C and padded instructions completed 4,836 guest runs across 1,612 fixtures with all 70 helper words. The tests include 1,120 interrupted executions. Only the unreachable instruction at index 77 was unvisited. The conversion model checks the two conversion stages and control restoration. It does not model all hardware exceptions.
- Three call windows and the complete `func_151A8F1C` wrapper passed 576 executions. Four corrupted stack arguments were detected. The other installed callers are `func_150EC520` and `func_151058B4`. The fourth call is present in retail only. Their pointer layouts agree at the ABI level. Separate translation units still use different descriptor types.
- SDK32 ran 3,996 direct calls and 3,072 through the wrapper across three optimization levels. All 24 negative controls failed as expected. Native runs used defined inputs, the real cosine C body and models of the two random helpers. The guest ran the original random helpers. Input overlap and invalid unsigned conversions were checked in the guest only.
- Both the embedded tools and an isolated sibling overlay passed eight fresh tests, including the earlier model with mutations between helper calls. Both passed shared checks. The existing sibling's 358 states were preserved. The 21 focused regression tests included both neighbors and the earlier recovery. The older standalone fixture used the original headers from `84af7d00` after newer headers introduced warnings. The production owner and the new suite used the current headers. Historical tests requiring the placeholder were outside this run. 11,287 earlier tool files were fingerprinted. The post-install checks repeated the input and image verification and reused the unchanged behavior tests.
- The ordinary Make ran one IDO compilation, both assembly-processor stages, padding and assembly. The full ELF matches the independent prediction and original-substitution link. The 738 changed bytes consist of 736 code bytes and 2 symbol-size bytes. All 1,454 other objects, 5,947 other named functions, 189,088 protected bytes across 720 owners and all conversion rows agree. The next dry run requested zero IDO invocations.

The separate host scene sample contains an empty function at this address. Its active build provenance is unverified. The host checkout, Release and saves were left untouched. Gameplay and hardware behavior remain untested.

## Checkpoint and next target

Evidence is in `conker/build/game-next-function-151432bc-n416-private`.

Production ELF SHA-256 `729a43ef87e8269122be8f72f6f62c1378d04c6da43791de8ffa48966dd5e12d`

Private evidence archive SHA-256 `90f84f79d33eaca3844b04cef237fae334792671d59e6d0fe526c6149720df01`

Total **5,016 / 5,527 (90.75%)**, Game **4,343 / 4,854 (89.47%)**, zero address drift and 511 still different. **235 more** exact functions reach 5,251 and the 95% goal.

Next is `func_151CE6D0`, the final zero-return stub in `generated_1FA770.c`. It has a 264-byte frame and 202 differences in 212 words. All five providers at its nine calls now match. The exact dispatcher `func_15149264` selects it through `D_8008A4E8[33]` at `0x151492B0`. The signed selector is at record offset `0x11` and the pointer is at ROM offset `0x22F02C`. Check its `void (*)(struct260 *)` interface and preserve the call to the sampler at `0x151CE92C`. See `next-callers.json` and `dispatch-next-33.json`. All earlier private holds remain uncredited.
