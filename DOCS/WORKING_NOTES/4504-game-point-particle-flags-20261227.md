# Game point particle flags

Two point effects now spill and reload the first random flag at sp+0x40 in their original 320-byte frames. Both previously used sp+0x44.

| Function | Direct words | Removed guard offsets | Remaining guards |
| --- | ---: | --- | ---: |
| [emitPointImpactEffects](../../conker/src/game/generated_1EF500.c#L655) (func_151C329C) | 229 / 271 | +0x2F8, +0x304 | 42 |
| [emitShortPointBurstEffects](../../conker/src/game/generated_1EF500.c#L778) (func_151C36D8) | 227 / 269 | +0x2F0, +0x2FC | 42 |

The retail IDO profile evaluates the combined expression in draw order, with the first draw controlling bit 6 and the second controlling bit 7. C leaves operand evaluation order unspecified, so other compilers use separate statements. The remaining differences cover temporary registers and the channel and request schedule after the two draws. Neither function receives compiler-only credit.

## Verification

- Run `python3 -B scripts/verify-point-particle-flags.py` after building to check the native flag combinations, fresh IDO bytes, each remaining guard, all 17 relocation sites per function and both complete linked slots against the US image.
- The private caller tests from Notes 3820 and 3821 exercised 832 impact and 256 burst cases each on retail, raw IDO and padded MIPS. These cover all four bit combinations and point changes between submissions.
- Each native routine passed 256 channels at -O0, -O2 and -O3. Each profile rejected mutations to count, extent, flag and coordinate source. Helpers were modeled. No gameplay was tested.
- The 19-function object was identical. Focused Make preserved all 1,475 object hashes, the ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,489 guard rows remain across 1,012 Game, 57 Init and one Debugger function.
