# Init actor sound creation

[playActorPositionalSound](../../conker/src/init_EB00.c#L707) (func_10010154) now forwards the requested sound ID to the direct allocator. The C in [Note 631](631-init-actor-positional-audio-creator-match-20261001.md) supplied the actor address as the second argument. The new guest test rejected the prior raw object when it supplied 0x80060000 in place of 0x628. Retail reloads the unsigned sound ID from sp+0x52. Word guards had concealed that difference in the linked image.

The C also returns the handle explicitly after positional allocation. [A Game caller](../../conker/src/game/generated_F15D0.c#L187) stores this result in the binding. The public prototype and the 80-byte frame are unchanged. The original code uses the whole incoming volume word for positional playback. The tests pass zero-extended u16 values per the current prototype.

## Return behavior

Both paths store the playback handle at actor offset 0x8E. If a test double clears the interaction state during retirement, the positional allocator is skipped and both streams store zero. The original leaves the retirement helper's return register untouched. C returns the initialized zero handle on this path. The test deliberately supplies a nonzero sentinel to distinguish the two outcomes. It does not establish that normal sound retirement deactivates an actor.

The compiler emits 125 words for the 124-word slot. The previous 46 guards are replaced by five checked instruction substitutions and one checked omission. The substitutions cover the early exit, two packed-state register uses, the direct handle store and the volume reload. Omitting the extra move at word 119 preserves the original return register in the linked image. This remains a guarded match.

## Verification

- Run `python3 -B scripts/verify-actor-sound.py` under WSL. The verifier checks all six rows, seven bindings, fitted code and linked slot against the US image. The raw compiler output and original each passed 504 guest cases. The checks include sound ID, handle, pan, mix, priority, callback identity, positional flags, range, coordinates and the retirement distinction.
- SDK32 with UBSan passed 2,560 cases per profile at -O0, -O2 and -O3 covering every actor ID. The helper calls are modeled. No audible playback or hardware acceptance is claimed.
- The other 53 functions in the translation unit retained their raw instructions and bindings. The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,264 guard rows remain across 941 Game, 56 Init and one Debugger function.
