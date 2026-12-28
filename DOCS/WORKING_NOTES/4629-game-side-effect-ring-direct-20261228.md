# Game side-effect ring update direct match - 2026-12-28

[updateSideEffectRing](../../conker/src/game/side_effect_ring.c#L11) (func_1519F4F0) now emits all 192 words with its 120-byte frame and nine bindings. This retires all 18 guards from [Note 2481](2481-game-side-effect-ring-update-byte-match-and-fixture-audit-20261115.md).

The US code image at 0x24D7B0 and linked D_800A8CF0 both contain 0x469C4000 (20000.0f). Use that literal for both horizontal bounds. The historical oracle initialized a synthetic 100000.0f. The new verifier supplies the retail initial value and checks equality and adjacent floats on both sides of zero for X and Z. The C assumes the original constant at entry. Callback writes during traversal do not change the cached bound.

Sequence the Z update before the X read with volatile accesses. Share the layouts in game/side_effect_ring.h. Compiling the literal separately keeps it out of two neighboring pools. Make checks the literal bits and references at +112 and +128 before binding the symbol.

## Verification

Run [verify-side-effect-ring.py](../../scripts/verify-side-effect-ring.py) in WSL after building the US image.

- The fresh IDO body matches the production object after binding the literal. All 36 neighboring compact functions retained their code and bindings. Five relocation records changed order within the target. The complete relocation multiset and every other byte of the fitted object were preserved.
- The linked guest passed 4,085 cases covering all reachable instructions, 432 slot-5 dispatcher cases, 96 connected floor-query cases and four mutation checks. Lower providers were modeled.
- Native SDK32 with trapping UBSan passed 290 cases per profile at -O0, -O2 and -O3 with strict aliasing on and off. Twelve mutation tests and a separate wrong-limit control failed as expected. Nonfinite and alias stress cases are guest-only. No gameplay or hardware test ran.
- Focused Make preserved the other 1,474 objects and the complete linked ELF including 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. The independently reproduced US ROM was 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,180 to 83,162 rows across 973 guarded functions (917 Game, 55 Init and one Debugger). Functions without guards rise to 4,329 of 5,246 Game (82.52%) and 4,946 of 5,919 overall (83.56%).
