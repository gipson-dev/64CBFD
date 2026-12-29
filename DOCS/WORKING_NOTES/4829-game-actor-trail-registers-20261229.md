# Game actor trail sampling

[sampleActorTrail](../../conker/src/game/generated_204660.c#L358) (func_151D7A38) now reads the actor once, copies the point directly and computes the record pointer inside the loop. IDO puts the previous position in the retail stack slot and schedules the loop branch and delay slot correctly. Words 76, 141 and 142 no longer need guards. Word 143 has a new compiler input. The 34 remaining guards adjust register fields, including the operand order of symmetric ring comparisons. The frame remains 200 bytes.

## Verification

After a US build, run `python3 -B scripts/verify-actor-trail.py` in WSL. The [verifier](../../scripts/verify-actor-trail.py) checks the compiler output against the guard offsets and register masks, three relocations, all 166 linked words against retail, slot 16 of D_8008A23C, the dispatcher and the integrator.

The private replay adapted [the ring sampling tests](../../tools/tests/test_game_record_ring_sampling_match.py) to the current source and objects. Each of the raw, fitted and retail streams passed 1,889 guest cases covering 165 of 166 instructions (offset +0x60 unvisited). The replay checked 314 fault prefixes, eight lazy accesses and 96 connected cases with the original dispatcher and integrator. The 32-bit native build at -O2 passed 264,704 executions within the prepared arena. The replay did not test 64-bit hosts or hardware gameplay.

Independent fitting reproduced the entire 23-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
