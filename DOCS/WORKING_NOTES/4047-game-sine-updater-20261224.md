# Sine phase updater matches without guards - 2026-12-24

The state pointer in `func_150F2480` now indexes the actor byte array with the signed displacement at 0x50 plus 0xF8. Using a pointer to an incomplete array lets IDO put the actor in the first operand of the unsigned addition at +0x10. This removes the sole guard described in [Note 1497](1497-sine-phase-update-restoration-and-match-20261017.md).

The compiler emits all 38 words directly after relocation. Only the addition changed. The eight relocations and 32-byte frame remain intact. The updater captures the state address once, reads amplitudes after the sine calls and reloads the clock for the second phase.

## Verification

Run `python3 -B scripts/verify-sine-updater.py` from the repository root with the US inputs and SDK32 toolchain.

- Compared raw relocated code, linked bytes and retail at ROM 0x11F930. Exercised all 38 words across 384 guest cases and 48 alias cases, plus 456 fault prefixes.
- Passed 144 cases with the original sine and wrap functions and 144 through slot 3 of the timer dispatcher. The native SDK32 tests passed 256 cases each at -O0 and -O2, with four effective negative controls. These tests retain the original bounded input domain and do not establish gameplay behavior.
- Make rebuilt generated_11F780.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,232 word guards across 1,706 functions and 4,209 guard-free functions (71.16% of 5,915).
