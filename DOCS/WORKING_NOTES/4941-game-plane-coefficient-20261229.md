# Game plane coefficient

[isOnNonpositivePlaneSide](../../conker/src/game/generated_CDE80.c#L884) now keeps coefficient0 separate from the local used for coefficient1. The signed origin reads, inclusive comparison and reuse of the adjusted second coordinate are unchanged from [Note 4731](4731-game-plane-side-20261228.md).

IDO emits 31 of 38 words directly, up from 21. Eleven old guard sites disappeared and one new site at word 24 accounts for the moved coefficient load. The seven remaining guards cover words 20, 24, 25, 26, 28, 29 and 30. IDO reads coefficient0 before scale. Retail does the opposite. These are independent reads from a valid stable plane. The two schedules use the same operands and operation order for the floating-point arithmetic. The comparison makes no claim about fault order on invalid memory.

## Verification

Run `python3 -B scripts/verify-plane-side.py` after building US. The verifier derives both schedules separately from the CSV, checks the two caller sites, and compares the linked and fitted slot against retail. A separate mutation run rejected all 448 single-bit changes to the seven words across both schedules.

The expanded suite includes cases isolating the coefficient0 term at the inclusive boundary. Retail, raw IDO and native SDK-width O0, O2 and O3 each passed 2,048 finite cases. All three native profiles rejected strict comparison and use of the discarded argument. No gameplay or hardware run was performed.

Both compiler profiles preserved all 27 neighboring functions and their bindings. Private and production links reproduced the baseline ELF. All 1,475 object hashes, map, binary and progress CSV stayed identical. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 846 guarded functions now account for 75,704 rows, comprising 72,853 modifications and 2,851 checks. Game has 796 guarded functions and 68,659 rows.
