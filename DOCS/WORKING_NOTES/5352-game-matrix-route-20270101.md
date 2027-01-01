# Matrix selection and point transformation

[transformDescriptorPointList](../../conker/src/game_16EE20.c#L2031)
(`func_1514654C`) now emits all 120 words with the retail 160-byte frame
and nine relocation bindings. XOR with zero preserves the unsigned joint
key until argument setup. A folded jump after the primary matrix load
recovers the lookup path schedule. This removes 11 of the 12 guards in
[Note 2036](2036-game-matrix-route-guarded-match-20261103.md), including
the insertion. At +0x13C, IDO adds t9 and v1 in reverse order. Retain
that guard and give no additional guard-free credit.

[The verifier](../../scripts/verify-matrix-route.py) checks eight direct
calls in the linked Game section against retail, up from five recorded
previously. Callers are func_150265CC, func_150C44A4, func_150D4AE0,
func_150FEFD0, func_150FF6E0, func_15102D90, func_151C5280 and func_151C62D0.

The checks cover 1,728 guest cases, 864 connected cases using original
instructions, overlapping buffers and 9,216 native 32-bit cases at -O2.
Native tests use the SDK converter and bounded callbacks for other helpers.
They do not verify live gameplay.

All 83 neighboring routines and the fitted object match the baseline.
Targeted production Make preserved 1,475 object hashes, ELF, map, code
image and progress.csv. All 5,919 converted functions match. The full
US ROM matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 60,736 guard rows across 721 functions. The US total is 67,082
across 765. Guard-free C remains 5,154 of 5,919 (87.08%).
