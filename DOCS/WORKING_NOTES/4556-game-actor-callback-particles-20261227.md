# Game actor and callback particles

[emitRandomizedActorParticle](../../conker/src/game/generated_1E37D0.c#L473) (func_151B7144) now emits all 121 words directly after relocation. Naming the second random flag restores the first flag's spill at sp+0x20. Separating the fixed render bits recovers the remaining instruction schedule. The two draws still select 0x40 and 0x80 in that order. All 45 guards were removed.

[createCallbackParticleRecord](../../conker/src/game/generated_1E37D0.c#L544) (func_151B7328) now matches 209 of 212 words directly. Declaring the record before the first flag places its spill at sp+0x48. The render flags again compile without schedule corrections. Only three of the previous 28 guards remain. At +0xD4, +0xD8 and +0xDC, IDO reloads and uses the saved payload header in v1 where retail uses a3. Both compute the payload address 16 bytes past the header and store it at header offset 4. No compiler-only credit was added for this routine.

## Verification

- The [regression](../../scripts/verify-actor-callback-particles.py) verifies eight actor and 19 callback relocations, 152-byte and 256-byte frames, the exact remaining register differences and both fitted functions against the US image.
- The actor passed 608 MIPS cases and 64 calls through the 16-word parent. Raw and fitted callback code each passed 448 MIPS cases and 64 calls through the 19-word parent. The tests include allocation failure, callback rejection and redirected record payloads.
- Each routine passed 2,048 SDK32 cases at each of -O0, -O2, -O3 and -O2 with LTO. Each rejected eight mutations. The tests use modeled providers and a floating-point reference backend. Hardware and gameplay were not tested.
- All 1,475 object hashes, ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match without drift. The audit retained 132 assembly entries. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Existing duplicate Make recipes and the integer-to-pointer warning in func_151B8370 remain. That cleanup helper passes the first word of the payload to func_1516972C. Check its callers and recover the pointer types separately.

85,506 guard rows remain across 959 Game, 56 Init and one Debugger function. Compiler-only matches total 4,287 Game, 436 Init and 180 Debugger.
