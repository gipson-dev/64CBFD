# Timed flight direct match - 2026-12-28

[emitTimedFlightBetweenEndpoints](../../conker/src/game/generated_10B7D0.c#L214) (func_150DE7C0) emits all 195 words after relocation. The seven remaining floating-point register corrections from the [flight callback](3276-game-flight-callback-match-20261218.md) are gone.

The original literals 0.18f and 706.0f recover IDO's allocation of f2 and f12. Make verifies the compiler pool against 3E3851EC and 44308000 with zero alignment padding before rebinding it to D_800A0D58. The verifier compares the pool with US offset 0x245818 and the linked data, checks all 24 relocation sites and compares raw and fitted code.

## Verification

- The flight verifier passed 128 MIPS cases, including coincident endpoints with distinct inherited stack words. SDK32 tests passed at -O0, -O2 and -O3. All six negative controls failed as intended. The fixture models the helpers and supplies inherited values explicitly. Gameplay and arbitrary host stack contents remain unverified.
- The other eight functions in the object kept their code and relocations. The rebuilt object matched the private prediction. The other 1,474 object hashes were unchanged. Four of 20,292 ELF symbols changed order. Symbol contents, remaining ELF data, map, binary and progress CSV were unchanged. The map trail emitter regression passed.
- All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. Independent reproduction matched the full 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,961 functions are guard-free. The remaining 82,475 rows cover 958 routines (902 Game, 55 Init and one Debugger).

## Follow-up

A literal trial for func_150CBF80 recovered the instruction order in isolation. Preserve the joint surface test's helper-driven span change when looking for a direct match. A fixed native span would bypass that behavior.
