# Piecewise envelope direct match - 2026-12-28

[updatePiecewiseEnvelope](../../conker/src/game_16DC80.c#L364) (func_151415D4) now compiles directly to all 69 retail words with no stack frame and both relocations intact. The [record dispatcher](../../conker/src/game_169510.c#L423) uses byte 0x71 to index D_80089D60. Slot 0x21 at 0x80089DE4 points to this routine in the linked ELF and at US offset 0x22E8A4. The routine returns one after advancing elapsed time.

Writing scale before the time difference in both products and putting the interpolated product before the baseline in the falling sum recovers all 13 register and operand differences from [Note 1056](1056-game-piecewise-envelope-match-20261006.md). The strict comparisons, live timestep read and repeated period subtraction remain unchanged. Invalid periods can still prevent termination.

## Verification

Run python3 -B -m unittest -v tools.tests.test_game_piecewise_envelope_match in WSL after linking. The first run overlapped linking and objdump could not read the production ELF. The completed build passed all nine tests.

- The original guarded candidate remains a compiler control. The suite compiles the installed source separately, checks exact words, rejects any production guard and verifies the callback slot. All 32 historical profile and scope controls and 11 semantic mutations were exercised.
- 6,480 finite guest cases per stream checked storage, ordered accesses, live aliases and return values. They reached 66 of 69 instructions. The three duplicate preludes remain outside that case coverage. The 32-bit native fixture exercised 3,240 finite cases. Special floating-point cases allow classification of arithmetic NaNs. Nonterminating cases were bounded in the guest. No hardware or gameplay claim.
- All 15 neighbors retained their instructions and relocation records. The entire fitted object, all 1,475 production object hashes, ELF, map, binary and progress CSV were unchanged. Existing sqrtf intrinsic and duplicate recipe warnings persist.
- All 5,919 linked functions match without drift. The 132 retained assembly entries passed the audit. The complete 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,967 of 5,919 functions (83.92%) are guard-free, including 4,350 Game, 437 Init and 180 Debugger. The remaining 82,332 rows cover 952 routines (896 Game, 55 Init and one Debugger).
