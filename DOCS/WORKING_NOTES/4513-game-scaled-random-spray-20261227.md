# Game scaled random spray

[emitScaledRandomSpray](../../conker/src/game/generated_19A8B0.c#L1266) (`func_151709B4`) now emits 118 instructions and both call relocations directly. One zero word completes the 119-word slot. This removes the complete fingerprint from [Note 1422](1422-scaled-random-spray-guarded-byte-match-20261015.md). Of the 118 rows, 71 checked unchanged words and 47 transformed the compiler output.

The nonpositive count path returns before using the scale. Computing the doubled vertical scale before the loop restores the retail multiply operand order. Scaling the three direction outputs in place and naming the horizontal integer and fractional components restores the original 248-byte frame and instruction schedule. The seven inputs and all 31 factory arguments are unchanged.

## Verification

- Run `python3 -B scripts/verify-scaled-random-spray.py` after building. It checks the unguarded IDO output, relocation targets, linked body and padding against the US reference at ROM offset 0x19DE64.
- The private and installed runs each covered all 118 instructions across 3,000 guest cases, 1,260 fault prefix pairs and six ABI captures across three caller windows. Another 640 cases used the connected direction, trig, factory and allocator code, including allocation failure.
- Native 32-bit tests passed 1,048,576 cases per profile at -O0 and -O2 with UBSan. All nine negative controls failed as intended. RNG, heap and registration behavior remain modeled. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,248 guard rows remain across 1,006 Game, 57 Init and one Debugger function.
