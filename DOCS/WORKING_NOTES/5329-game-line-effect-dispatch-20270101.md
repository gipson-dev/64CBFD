# Line effect dispatcher

[dispatchLineEffectSamples](../../conker/src/game/generated_176A00.c#L1136)
(`func_1514C470`) declares the steps in Z, Y, X order and initializes
the Y cursor beside the other coordinates after computing the steps.
The constructor call, interpolation arithmetic, callback reload and
early termination remain as in
[Note 2930](2930-game-line-effect-dispatcher-match-20261207.md).

IDO emits 109 of 130 words directly, up from 95. Both relocation sites
are identical. [The regression check](../../scripts/verify-line-effect-dispatch.py)
independently reconstructs the remaining FP register rotation, save order
and loop schedule, checks every ledger row and compares the complete
linked slot with US ROM offset 0x179920. The raw comparison retained all
33 neighboring compiler bodies and bindings. Only the dispatcher digest
changed in the shared literal-pool manifest.

The guest oracle checked raw and retail code across 656 cases and reached
129 executable words. The SDK32 fixture passed 408 cases per profile at
-O0, -O2 and -O3. This partial reduction earns no guard-free credit.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
