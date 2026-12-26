# Actor hit response and participant notifications

`func_1505B9C4` (`applyActorHitResponse`) retains the seven-argument ABI and 104-byte frame described in [Note 3904](3904-game-hit-response-20261223.md). The linked slot is local to the branch that uses it. Both notifications use the same participant record, whose lifetime ends after the second call. IDO now places it at sp+64. After damage and linked action handling, the same 32-bit temporary carries the participant and sound addresses.

The change reduces 54 guards to 30. Twenty-one adjust stack offsets, seven schedule arguments and a spill, and two bind the actor state alias. The spill moves into the call delay slot at word 303. The function remains guarded. Run `python3 -B scripts/verify-game-hit-response.py` under WSL to check the raw instructions, schedule, stack operands, alias, 54 relocation sites and all 479 linked words.

Separate private tests entered through the two original call sites at 0x1505C7B0 and 0x1505D1A0. Retail, raw IDO and padded MIPS agreed across 1,600 cases, including 3,200 participant notifications, 977 callbacks and 489 reaction starts. Native 32-bit tests passed at -O0, -O2 and -O3. Each profile rejected mutations of the lift threshold, stun protection, key bypass and immunity mask. Helper and callback internals were intercepted. No live gameplay was tested.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,710 guard rows remain across 1,165 functions, including 1,107 Game, 57 Init and one Debugger function.
