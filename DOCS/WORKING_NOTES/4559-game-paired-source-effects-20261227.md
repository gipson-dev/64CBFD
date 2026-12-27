# Game paired source effects

[emitPairedSourceEffects](../../conker/src/game/generated_E8C10.c#L602) (func_150BD070) emits both command 51 bursts and two closing point effects. Separating the five fixed bits in 0xCE00 leaves the random draws and their order intact. IDO now emits all 436 words without any of the previous 53 temporary register guards. The frame is 400 bytes.

The existing build binds the 64-byte literal pool to D_8009FEFC. The 32 pool references are part of the 71 relocations. The unpadded instructions and all bindings agree with the production object after naming that section. The pool itself matches the ROM at offset 0x2449BC.

## Verification

- [Paired source regression](../../scripts/verify-paired-source-effects.py) checks the command 51 caller with failed and successful allocations, child writes and the second read of the first source. The SDK32 harness exercises 256 seeds at each of three optimization levels, including all combinations of the random mode bits. Removing bit 0x4000 failed at each level.
- All 1,475 production object hashes, the ELF, map, binary and progress CSV stayed identical. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The independent 67,108,864-byte US ROM check passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The build still reports duplicate Make recipes. No gameplay or hardware testing was performed.

85,353 guard rows remain across 957 Game, 56 Init and one Debugger function. Compiler-only matches now total 4,289 Game, 436 Init and 180 Debugger.
