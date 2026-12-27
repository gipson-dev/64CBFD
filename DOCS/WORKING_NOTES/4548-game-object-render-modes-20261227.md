# Game object render modes

[writeCapturedObjectRenderModes](../../conker/src/game/generated_1E0560.c#L636) (func_151B4A14) now emits all 89 words directly with the original 104-byte frame. The unsigned zero mask on the blue assignment lets IDO keep the captured opacity in v0. The helper may mutate the captured object. The custom path still writes alpha before reading opacity and writes blue, green and red in that order, including when outputs alias. The fallback retains its fourteen arguments and unsigned byte result.

The previous [guarded version](4505-game-object-render-modes-20261227.md) used a full-slot manifest. Removing its 89 rows retires four register corrections and 85 unchanged-word checks. Both call relocations remain intact.

## Verification

The [regression](../../scripts/verify-object-render-modes.py) now requires an empty guard set for this callback and compares the full raw compiler output and bindings against the installed object. It checks the callback registration at ROM 0x2345D4 and compares the linked and retail instructions.

- Each of the retail, raw and fitted MIPS streams passed 8,268 cases, including helper mutations, aliased outputs and 166 fault prefixes.
- The 32-bit native harness at -O2 used the current body for 8,192 full-memory and 4,096 output-alias cases. It extracts the fixture from the pinned tools test. Changes to that fixture may require updating the extractor. No gameplay or hardware tests were run.

Focused Make rebuilt the owner and fixed-span points companion. The complete 17-function object, all 1,475 object hashes, ELF, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

85,937 guard rows remain across 971 Game, 57 Init and one Debugger function. Direct matches total 4,275 Game, 435 Init and 180 Debugger.
