# Game side ring emitter

[emitSideRingSamples](../../conker/src/game/generated_1CC440.c#L267) (func_1519F7F0) copies the packet position before computing the time step. The copy is independent of the multiplication. This preserves the sequence of floating-point operations while changing how IDO assigns registers and schedules the surrounding instructions.

The [previous match](2484-game-side-ring-emitter-literal-pool-and-byte-match-20261115.md) used 126 guards. The new body uses 91 and emits 324 of 415 words with matching relocation metadata directly. When the three constants are assigned their US addresses, the unguarded code differs at 87 words. The 280-byte frame and all 15 fitted relocation sites remain intact.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-side-ring-emitter.py` from the repository root in WSL after building US. The verifier checks the raw digest, three literal values, guard rows, relocation pairs, all 1,660 linked bytes and the actual source body in the native harness.

- Retail, raw and fitted MIPS each passed 568 cases reaching 407 words. Ordered floating-point operations, provider arguments and all eight transition bytes agreed. Six guest mutations were detected.
- Each version passed 2,048 connected side-query cases and 32 dispatcher cases. Cleanup tests reproduced the retail low-address store attempt at 0x64. The model stops before that store and does not emulate hardware faults.
- The 32-bit native tests ran 343 cases per profile at O0, O2 and O3 with strict aliasing on and off and undefined behavior checks enabled. All 12 mutations were detected. The native fixtures exclude opaque transitions and nonfinite inputs. The existing inverseLength warning remains for an excluded case where progress exceeds one without sufficient motion.
- The private 39-function object and ELF matched production. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Gameplay and hardware were not tested.
