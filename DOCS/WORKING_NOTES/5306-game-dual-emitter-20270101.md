# Game dual emitter scheduling

[emitActorPositionAndPayloadEffects](../../conker/src/game/generated_DFBF0.c#L523)
continues [Note 2697](2697-game-dual-actor-emitter-match-20261125.md).
An IDO-only label separates parity calculation from staging the first
effect submission. The original field order gave the best result among
120 permutations. The new schedule recovers 21 instructions and needs
17 new guards, bringing direct matches from 99 to 103 of 184.
The 248-byte frame, ten relocation sites, five neighbors and two
alignment words stay fixed.

Run python3 scripts/verify-dual-actor-emitter.py --replay in the
configured WSL environment to check the guards, registry slot 5,
linked body and 680 guest cases. All 184 retail words were exercised.
The private parent replay covered 384 cases including 48 child calls.
Native SDK32 tests passed 672 cases per profile at -O0, -O2 and -O3
and detected 17 source mutations. The tests model providers and
compare observable packets. They do not prove identical fault order
for raw private stack accesses or live rendering.

Production checks in conker/build/asm-5312-private compare 1,475
objects, ELF, binary, map and progress against 0e4c29592.
The US ROM retains SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
