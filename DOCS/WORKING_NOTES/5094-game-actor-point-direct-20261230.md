# Game actor reference point direct match

[transformActorReferencePoint](../../conker/src/game_18D770.c#L266)
(`func_151606A8`) builds a matrix from the actor's transform, reads
the three signed translation components and transforms the reference
point at `D_800A66B4`. It writes the resulting coordinates through
the live destination pointer. The callback is registered through
`D_8008B0F0` at image offset 0x22FBBC.

The jump to the next label after taking the address of the transform
slot lets IDO keep that address in v0 across the translation reads.
The compiler now emits the extra load and the full 63-word routine
with its 136-byte frame and four relocations. The previous 62-word
body required eight guard rows, including one insertion.

The [verifier](../../tools/experiments/game_actor_point_transform_match.py)
rebuilds the guarded predecessor in isolation. Both paths produce
the same object and ELF as production. All 77 neighboring functions
retain their raw code and bindings. All 189,088 protected Game data
bytes match. The [tests](../../tools/tests/test_game_actor_point_transform_match.py)
cover every instruction in 32 guest cases and exercise the live source
in 4,096 native cases per profile at -O0, -O2 and -O3 with UBSan.
They reject a changed instruction, reintroduced guards and three
independent whole-image corruptions.

The production recount reports 5,919 linked matches with zero drift.
The 67,108,864-byte US ROM matches SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
