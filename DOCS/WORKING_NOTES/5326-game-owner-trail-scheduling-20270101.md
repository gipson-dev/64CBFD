# Owner attachment trail scheduling

[updateOwnerAttachmentTrail](../../conker/src/game/generated_1B8F40.c#L259)
(`func_1518C0B8`) scopes the inverse length to the nonzero direction path
and the release velocities to the full-ring path. IDO now supplies the
multiply delay and both branch displacements described in
[Note 3215](3215-game-owner-trail-match-20261217.md). The two independent
mode constants at +0x424 and +0x428 still require a swap. The compiler
matches 288 of 290 words and all four delta-time relocations.

[The regression test](../../tools/tests/test_game_owner_trail.py) builds
the raw object and verifies the two remaining guards against production.
The dispatch replay compared 384 cases and reached 284 retail words.
The native 32-bit fixture passed at -O0, -O2 and -O3 and rejected six
mutations. All eight other compiler bodies and relative relocation sites
were unchanged. These checks do not establish gameplay acceptance.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
