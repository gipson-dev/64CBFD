# Game motion target scheduling - 2026-12-28

[updateVerticalTargetVelocity](../../conker/src/game/generated_10CD70.c#L158) (func_150DFCA8) now computes the tick-scaled displacement in a separate float before adding it to position. The selected IDO object emits 61 of 63 retail words directly, up from 39. At offsets +0x70 and +0x78 IDO loads the upper-region speed into f0 and negates it in place. Retail loads into f14 and negates into f0. The two guards retain the same global binding and the original arithmetic.

The build selects the existing RETAIL_FUNC_150DFCA8 variant for this callback. The base compile's placeholder remains excluded from the link for this slot. Both compiles preserved the other 12 functions and normalized pools. The neighboring tile fade regression passed 2,161 cases per native profile.

[Tools 35b11d17](https://github.com/gipson-dev/64CBFD-Tools/commit/35b11d173355f5cfa689e178a7684e52ff4caaf9) updates the independent body and expected offsets. All six tests in tools.tests.test_game_motion_target_clamp_guard_match passed, including 1,167 guest cases across retail, raw and fitted code, 15 alias cases, three caller cases, 60 covered words and three alternate link layouts. Four stale word and relocation checks rejected altered inputs.

[The live verifier](../../scripts/verify-motion-target.py) checks the selected object and exact register changes. The named SDK32 fixture passed 1,152 cases and nine controls per profile at -O0, -O2 and -O3. The fixture isolates the callback because unrelated native routines in this unit lack declarations. The alias inventory passed at 794 names.

Against 212f1db01 the independent link and production build preserved all 1,475 fitted object hashes, the ELF including 20,292 symbols, map, binary and progress CSV. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private point-slot variants reduced the difference count by changing the shift and add order. The existing register-only match was retained. The ten-point line variant read its step factor before the first point stores and was rejected because that changes alias behavior.
