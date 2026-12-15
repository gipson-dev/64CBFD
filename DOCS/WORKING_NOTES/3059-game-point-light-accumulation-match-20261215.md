# Point light accumulation in `func_1515E888`

The production US build matches all **191 words** at `0x1515E888..0x1515EB84` (prepared ROM `0x18BD38..0x18C034`, end exclusive). The [C owner](../../conker/src/game/generated_18A8F0.c) previously returned zero. The linked slot had 175 different words. The new 112-byte frame, saved registers and five relocations come from C. **152 words match directly and 39 use expected-word guards.** No instructions were inserted or omitted.

The installed recount is **5,021 / 5,527 (90.84%)** with zero address drift. Game is **4,348 / 4,854 (89.58%)**. Init remains 492/492 and Debugger 181/181. The other 506 converted functions still differ. The 95% threshold is 5,251 matches at this denominator, leaving 230.

## Interface and light calculation

The only aligned direct call in the original image is at `0x15130FB0` in `func_15130A9C`. Its first argument is a signed halfword. The callee homes and ignores it. The next three arguments truncate single-precision coordinates toward zero. The caller passes 255, a pointer to three output bytes and two zero words on the stack. It consumes the result as three unsigned bytes and stores halfwords. The current caller remains a stub. The test covers its 23 original instructions from `0x15130F74` through `0x15130FCC`, with no matching credit for the caller.

The function forwards the remaining seven arguments to [the point-color helper](2798-game-point-color-shade-guarded-match-20261201.md). It starts from the resulting RGB bytes and scans one fewer pointer than the low seven bits of `D_800D9E21` indicate. Counts zero and one skip the table. Entries start at index zero in `D_800D9E28`. Null entries contribute nothing.

The alternate C suggested the formula. The original [instructions](../../conker/asm/18A8F0.s) establish signed halfwords at offsets 14, 16 and 18, unsigned RGB bytes at 5 through 7 and unsigned strength at 47. The new type describes only that prefix. The weight is strength times 2048 divided by squared distance, capped at one. The order `dz² + (dx² + dy²)` preserves single-precision rounding. The routine delays the final stores until after all contributions, truncates each channel and caps values above 255.

The code preserves the original division at a coincident point. The guest model tests infinity for positive strength and NaN for zero strength, with its own invalid-conversion convention. Native tests use nonzero distances. Hardware exception behavior and a portable host policy for the zero-distance case remain unverified.

## Compiler and verification

- The five-stage generated owner uses the existing IDO O2/g3, MIPS II, o32 profile with loop unrolling disabled. The explicit Z load and eight bytes of stack padding recover the original frame. The sole existing warning 712 in `func_1515FBC4` remains.
- Eighteen guards schedule independent coordinate work. A symbolic check compares the rounded operations and the final expression, including the order of both sums. Twenty-one guards exchange F4 and F10 over the color updates and one final conversion. All 56,471 prior rows remain in place. The two padding paths agree on function bodies and bindings. The generated object equals the independent original-assembly substitution. The padder rejected 39 stale words and 39 stale relocation specifications. Five link layouts passed 30 GNU links and five binding controls.
- Native SDK32 tests ran 576 inputs at three optimization levels with a modeled base-color provider. All 1,728 executions and 33 negative controls passed. Cases include all count bytes, null and repeated pointers, signed extremes and output aliasing a light color.
- The MIPS suite ran 2,100 complete executions, including 954 through the original caller window, plus 2,452 interrupted executions. It connects the real base-color and lookup routines with an empty list. The raw and retail runs agree on calls, output, memory and public access order. Private coordinate loads occur in a different order. The padded and retail runs also agree at the tested access boundaries. Seven nonnegative branches after unsigned loads skip the 22 unvisited words. No other local branch enters those fallthroughs.
- Focused regressions covered all 113 words of the base-color routine in 379 cases plus 128 with the connected lookup. They also covered 3,939 distance-trigger cases, 2,050 phase cases, 864 dispatches and 16 connected phase paths.
- Both tools namespaces passed eight fresh tests and an installed image check. The second used an isolated copy to preserve the separate tools checkout. Shared checks verified 11,317 prior files by fingerprint. The private Make evidence and historical broad suites were reused.
- Production Make invoked IDO once. A subsequent dry run required zero invocations. All 1,454 other objects, 5,947 other named functions, progress tables and 189,088 data bytes in 720 protected owners held steady. The independent link, prediction, private Make and installed ELF agree with zero exclusions. The 571 changed bytes comprise 569 in the function and 2 in its symbol size. Seven image corruption checks passed.

The production ELF SHA-256 is `f729fe530cfd1f1a72a76ff1d42cc9a5f323d6e3a97408016c548cfd12909ae9`. The private replay archive SHA-256 is `bcdafb73989ff5f0958db7e1e2212255b650c2ebd33178444c26d5ddf175dc07`. See the [experiment](../../tools/experiments/game_point_light_1515e888_match.py) and [tests](../../tools/tests/test_game_point_light_1515e888_match.py).

## Next function

Check `func_1515EC78` in the same owner. Its 191-word slot has 183 differences and a 128-byte frame. The original call at `0x1515E108` is inside the still-unmatched `func_1515D914`. The transform helper `func_150A7960` already matches its 40 words. Review the sentinel position and cached transform paths before testing light output.

The sampled PC-port scene source has empty stubs for the target, its parent and the base-color helper. That sample does not establish which code the active host build uses. No host source, Release artifact or save was changed.
