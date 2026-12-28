# Game emitter presets - 2026-12-28

[emitElevatedActorPreset](../../conker/src/game/generated_EC420.c#L430) (func_150BFFE0) now emits 127 words directly. Assigning the floating-point fields together and preserving the original byte order at offsets 0x1C through 0x1F removes all 45 guards. The actor snapshot still precedes the first call and the two height additions remain separate.

[submitPositionedEmitter](../../conker/src/game/generated_113D60.c#L543) (func_150E75A0) now emits 76 words directly. The IDO-only reserved word restores the sampled byte at sp+0x28 and the descriptor at sp+0x2C. Grouping scale, size and color writes removes the remaining scheduling differences. All 43 guards were removed.

## Verification

Run [verify-emitter-presets.py](../../scripts/verify-emitter-presets.py) in WSL after building the US image.

- Both raw compiler outputs agree with the original assembly, fitted objects and US image. The frames remain 160 and 136 bytes with 14 and three relocation sites respectively. All 36 other main-unit routines retain their bodies and relative bindings.
- The actor model passed 128 cases on each of three streams, 195 interrupted-access comparisons and 32 caller-window cases per stream. Raw and retail traces agreed. Native checks passed 8,192 cases per profile and rejected seven mutations.
- The positioned model passed 452 cases on each stream and 24 rebasing cases. The scan found calls from func_150E7290 and func_150E7C9C. Native checks passed five scenarios per profile including the dispatcher and detected all twelve mutations.
- Both native tests ran at -O0, -O2 and -O3. Helpers were modeled. No gameplay or hardware test ran.
- Focused Make preserved all 1,475 production object hashes, the ELF with 20,292 symbols, map, binary and progress CSV. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 82,830 to 82,742 rows across 966 guarded functions (910 Game, 55 Init and one Debugger). Functions without guards rise to 4,336 of 5,246 Game (82.65%) and 4,953 of 5,919 overall (83.68%).
