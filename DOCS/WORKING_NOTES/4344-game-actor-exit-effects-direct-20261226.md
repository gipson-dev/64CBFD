# Actor exit effects directly from C

[Note 2473](2473-game-actor-exit-effects-and-cartridge-check-match-20261115.md) recorded nine stack-offset guards for func_150C3D5C in game_EF410.c. The native alias is emitActorExitEffects. Keeping the decoded cartridge address and the final randomized lifetime in named locals places the position at SP+0xE0 and descriptor at SP+0xEC in the original 256-byte frame. The read, comparison, conditional two-word write and random draws retain their original order.

Run python3 -B scripts/verify-game-actor-exit-effects.py with the tools submodule available. Fresh IDO matches all 240 words and 14 relocation sites without guards. The linked image matches the US slot including its final zero padding word. The verifier also compares both caller windows, the constructor and the decoder with US bytes.

The guest oracle reached all 240 words in 512 finite-coordinate cases per stream with three read policies. The caller tests passed 768 cases per stream through the exit window and type-0x33 wrapper. Native SDK32 used the current named radial emitter declaration and constructor in place of the historical anonymous parameter array. It passed 512 cases and rejected eight mutations at each of -O0, -O2 and -O3. The native fixture models the conditional write in an eight-byte buffer. These checks do not exercise a physical cartridge or the complete parent state machine.

All 17 neighboring functions retained their instructions and relative relocations. Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,254 guard rows remain across 1,191 functions, including 1,132 Game, 58 Init and one Debugger function.
