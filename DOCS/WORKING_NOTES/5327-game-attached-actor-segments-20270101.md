# Attached actor segment emitter

[emitAttachedActorSegments](../../conker/src/game/generated_E2DA0.c#L359)
(`func_150B6110`) now compiles directly to all 208 retail words.
Scoping width to the emission branch reduced 12 store differences to three.
Initializing the packet's zero halfword before duration resolved the rest.
The fields are distinct and all stores precede the first packet use.
The callback signature, state transitions, RNG calls and loop remain as in
[Note 3016](3016-game-segment-emitter-callback-match-20261213.md).

[The regression check](../../scripts/verify-attached-actor-segments.py)
compares unpatched IDO output and all 17 relocation sites with production,
then binds the symbols and compares with the US bytes at offset 0xE35C0.
All 11 neighboring compiler bodies and their relative relocations stayed
identical. The retail replay regenerated 1,177 finite vectors with the
archived SHA-256. The native fixture passed all three dispatch forms at
-O0, -O2 and -O3. These checks cover the callback, not gameplay acceptance.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
