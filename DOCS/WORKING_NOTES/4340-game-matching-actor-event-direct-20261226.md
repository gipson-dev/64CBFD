# Matching actor event directly from C

[Note 094](094-game-duplicate-masked-field-store-match-20260926.md) used volatile accesses to retain two stores in func_151355B8. The native alias is handleMatchingActorEvent. The first statement now captures the result of clearing bit zero in place. A separate statement stores the result again. IDO keeps both writes and uses the retail registers on both match paths. All 40 words and the call relocation match without guards. Other compilers may coalesce ordinary stores.

Run python3 -B scripts/verify-game-matching-actor-event.py with the tools submodule available. It compares fresh IDO output with the fitted object, checks the linked slot and the direct call from func_15135480 against the US image and runs 5,120 MIPS cases. All byte selectors and four combinations of word and byte equality are covered. The guest observes both stores and intercepts func_1516972C at entry. SDK32 passed 1,024 cases per profile and rejected wrong-mask and wrong-condition variants at -O0, -O2 and -O3. The native fixture models only the accessed fields. No full caller or gameplay run.

All 57 neighboring functions retained their raw code and relative relocations. Independent padding and assembly with the auxiliary objects reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,310 guard rows remain across 1,197 functions, including 1,138 Game, 58 Init and one Debugger function.
