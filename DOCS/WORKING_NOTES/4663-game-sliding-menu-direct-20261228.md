# Game sliding menu direct match - 2026-12-28

[updateSlidingMenuFrameAndOpacity](../../conker/src/game/generated_E4070.c#L158) (func_150B6E3C) compiles directly to all 152 retail words with six relocations, no frame and no alignment tail. All 114 guards from [Note 3013](3013-game-menu-frame-opacity-callback-match-20261213.md) have been removed.

## Recovery

The generated owner now uses the existing paired compilation rule. Only this callback comes from the extra IDO -O2 compile. The primary object and the separate menu particle burst keep -O2 -g3 -Wo,-loopunroll,0. The build performs one extra compile when this owner is rebuilt.

The phase and frame gate compare the current Y position with the signed target. Converting the target at each use and multiplying the ticks directly recover the original register lifetimes. The settled path loads the opacity into its own accumulator. On overflow, phase three installs the new image, sets callback 8, restores full opacity and returns. Clearing the accumulator after that return restores the instruction order for other phases.

## Verification

- [The regression](../../scripts/verify-sliding-menu-frame.py) compares raw bytes and bindings with the fitted object, then binds the words and compares the complete ELF and US ROM slot. All 149 statically reachable instructions ran across 11,378 model cases. The other three words remain checked by the binary comparison.
- Four retail registry call windows passed with both stack alignments, including skip paths. The SDK32 harness ran 11,378 cases through direct, indexed and volatile callback calls at each of -O0, -O2 and -O3, totaling 34,134 calls per profile. It rejected three mutations affecting tick rate, terminal phase and opacity. The checks cover modeled execution and defined arithmetic inputs. Hardware and visual gameplay were outside the test.
- All 21 functions in the fitted object stayed byte-identical. All 1,475 production object hashes, the predicted and actual ELF including 20,292 symbols, map, binary and progress CSV matched the prior build. Existing duplicate Make recipe warnings remain.
- The linked count is 5,919 of 5,919 with zero drift. All 132 retained assembly entries passed the audit. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The guard-free count reaches 4,969 of 5,919 (83.95%), including 4,352 Game, 437 Init and 180 Debugger. The remaining 82,173 rows cover 950 functions (894 Game, 55 Init and one Debugger).

## Other trials

Forty compiler profiles for func_16000F8C produced either a shorter body or the same five differences. Private profile trials for Init functions func_10001420, func_10008CE8, func_1000C530, func_1000F568 and func_10010154 also produced no direct match. No Init or Debugger change was installed.
