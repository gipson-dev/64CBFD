# Debugger float display and signed zero

`func_16000F8C` (`drawDebuggerFloat`) checks whether a raw float has any non-sign bits set. Doubling a signed representation can overflow. The previous body with the array arguments corrected returned failure code 2 on negative zero in the native -O0 harness with and without UBSan. GCC did not trap the overflow. Shifting unsigned bits left by one preserves the retail test for both zeros. The label NaN also applies to infinities and nonzero subnormals. The format path uses the promoted double. Passing the string arrays directly removes the pointer warning here.

Run `python3 -B scripts/verify-debugger-float.py` with Unicorn available. Raw and fitted guest code each passed 6,144 cases across row boundaries, both signs, all exponent fields and three fractions. At -O0, -O2 and -O3 the SDK32 harness passed 2,048 cases per profile and rejected a control that treats negative zero as nonzero. Formatting and drawing are modeled. No aligned direct JAL or literal entry pointer was found in the US image. Indirect reachability and live display remain unverified.

The complete 23-function raw text, symbols and relocations were unchanged. All five register guards remain, covering the bits load, mask, shift, doubling and branch. No new direct match is credited. The two guarded Debugger functions still use 49 rows. Production preserved all 1,475 object hashes, ELF, map, binary and progress CSV.

Existing duplicate Make recipe and unrelated pointer warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

91,474 guard rows remain across 1,214 functions, including 1,153 Game, 59 Init and two Debugger routines.
