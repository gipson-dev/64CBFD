# 3612. Player jump and swim input, 2026-12-21

`func_1505F298` in `conker/src/game_83300.c` replaces the zero-return placeholder. The production US image matches the 1,137 words at ROM offsets `[0x8C748, 0x8D90C)`.

## Caller and behavior

The original `func_1504CB98` calls this routine at 0x1504EF30 with the actor and the controller pointer from `D_800CC284`. Its production C body is still a placeholder. The jump handler reads held buttons and stick Y from the pad, and newly pressed buttons from `D_800CC288`.

The handler selects swim and surface animations, responds to ledge input, applies jump velocity and gravity, and detaches supported linked actors. It calls `func_1506045C` for action dispatch and reloads the motion state afterward. The airborne spin uses the previous airborne byte, the held A button and the elapsed tick increment. Releasing A can also shorten a regular jump.

## Stack-dependent water behavior

The branch at 0x1505F3D8 bypasses the animation initialization when the water path runs with a nonzero mode other than 1. Retail then reads the prior stack word at sp+0x8C. The same source file contains a writer of water mode 100 in `func_15058F24`. Its existence alone does not establish that a player reaches the branch during gameplay.

The matching IDO build preserves this stack-dependent read. It relies on that compiler's output and is not portable C behavior. Other builds initialize animation to zero. Native replay therefore compares against a cleared retail stack. Of 6,000 MIPS comparisons, 126 produced different retail results with a seeded slot versus a cleared one. The unadjusted IDO object matched retail for the seeded cases as well.

## Verification

* IDO emits the 144-byte frame, all 20 call positions and 1,137 words. Normal bindings yield 936 direct word matches. The other 201 have checked ledger entries. The schedule moves independent loads, rotates six temporary registers, swaps two floating temporaries and restores the taken-only jump-gate preload. No insertion or omission rows.
* The schedule rejected a bit change in each of 1,137 words and removal of each of 100 relocations. The assembler processor and padder retained all 88 neighboring functions and their relocations.
* Guest replay compared state, arguments and callback order across 6,000 cases covering all 12 external helper targets. Native 32-bit x86 replay with undefined-behavior traps matched all 20,342,984 bytes at each of -O0 and -O2. The callbacks are simulated. No gameplay or hardware rendering claim is made.
* The independent ELF prediction, isolated link, Make mirror and production image agree at SHA-256 `e7f990dcec60141d97974029de0afca8568e0433b5a57bb0c523b67f46667a5b`. Checks covered 1,455 objects, 5,914 other sized functions and 189,088 protected bytes across 720 owners.
* Production recount gives 5,497 / 5,510 (99.76%) overall and 4,824 / 4,837 (99.73%) in Game. Thirteen remain, all in Game, with zero address drift.

## Replay

Run from the repository root with a built US image, Unicorn, MIPS tools and a 32-bit x86 compiler. Supply the postprocessed compact object before padding.

```sh
python3 -m tools.experiments.game_jump_1505f298_guest "$COMPACT_OBJECT" --ledger
python3 -m tools.experiments.game_jump_1505f298_native conker/src/game_83300.c
```

Tools commit `a5924d20`. The next remaining function by word difference count is `func_151E6C1C`.
