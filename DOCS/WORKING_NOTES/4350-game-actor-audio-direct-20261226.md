# Actor audio directly from C

[Note 2242](2242-game-actor-audio-handle-and-init-api-guarded-match-20261110.md) established the handle ABI and guarded match for func_15060778. The native alias is playOrUpdateActorSound. Mode 3 checks the second handle slot and updates a matching sound. Otherwise it requests a restart. Flag 4 selects the spatial path.

Declaring the effect first and reusing the handle for the helper result restores the two retail spill locations at sp+0x44 and sp+0x54. Both creation helpers return u16, so assigning the result to s32 and then writing it to the selected u16 slot preserves the entire value. All 174 instructions now compile directly with the six original relocations and 88-byte frame. No Init ABI or caller changed.

## Verification

Run `python3 -B scripts/verify-game-actor-audio.py` in the configured Linux build environment. The test uses the current Game and Init sources. The historical adoption suite retains its original frozen inputs.

- Raw and fitted bytes and relocations agree. The bound object and linked ELF match the 696 bytes at US ROM offset 0x8DC28.
- All 1,447 guest cases passed and visited every instruction. The five original call sites passed 296 full parent runs and 12 window runs, with 288 connected calls. The fifth caller was checked only within its window. All five passed the return register liveness check.
- Native SDK32 at -O0, -O2 and -O3 reproduced 12,668,068 bytes per profile across 1,447 Game, 2,160 Init and 772 caller cases. The -O2 controls detected changes to the restart bit, handle write and volume adjustment. Helper behavior is modeled. No live audio or hardware test.
- The complete raw translation unit changed only the eight spill offsets. All 87 neighbors and all relocation sites were preserved. Existing unrelated pointer conversion warnings remain.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,211 guard rows remain across 1,190 functions, including 1,131 Game, 58 Init and one Debugger function.
