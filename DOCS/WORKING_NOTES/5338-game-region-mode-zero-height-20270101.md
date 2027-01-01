# Mode 0 region height and nearest-bound selection

[emitRegionModelGroupEffects](../../conker/src/game_39750.c#L392)
(`func_1500C2F0`) now uses the scoped upper distance and chained height
stores from [Note 5337](5337-game-region-emitter-pair-direct-20270101.md).
Declaring the sample ahead of the nine-model table keeps its stack
address intact. IDO emits the seven formerly guarded words between
+0x1B0 and +0x1D4, including the branch-likely and its delay slot.

The original [mode 0 match](3426-game-region-emission-mode-zero-match-20261219.md)
used 25 guards. Fourteen literal binding rows, two loop branches and two
clock scheduling rows remain. The raw function has 375 words, 45 relocation
sites and a 280-byte frame. The clock guard inserts one delay-slot NOP
for a 376-word linked slot. An explicit jump before the clock call produced
the right length but swapped f28 and f30 at eight sites. That trial remains
private. The guard-free function count stays unchanged.

The raw object comparison found exactly seven changed words and no changes
to the relocation map, layout or six neighbors. Private padding and assembly
reproduced the production object. [The emitter regression](../../scripts/verify-region-emitter-pair.py)
checks the mode 0 height span and remaining guard offsets alongside the
two direct matches. It runs 256 guest cases per mode and the same 768
native cases at each of -O0, -O2 and -O3. The deterministic fixture checks
the clock and random sequence, descriptor values, model and emission count
using stubbed engine calls. No visual gameplay test ran.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
