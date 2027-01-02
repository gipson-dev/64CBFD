# Actor point effect forwarding - 2027-01-02

[forwardActorPointEffect](../../conker/src/game_161520.c#L1906)
(func_1513A594) passes the point, slot byte and context to func_1513A5E0.
Retail then reads the actor link at +0x1D4 once and branches to the next
instruction. The redundant actor test after the volatile read reproduces
that schedule. It cannot protect a null actor. The caller must supply a
valid actor. All 19 words now match with only normal call relocation.
Removed three guards. The other 51 primary functions were unchanged.

[The caller](../../conker/src/game/translation_units/161520_actor_point_effects.c#L88)
uses struct102 *, vertex * and ActorEffectSurface * for the first three
arguments. The definition still uses struct127 * and two s32 words.
These fit the o32 argument slots, but the C declarations are incompatible.
Resolve the shared types before relying on a native cross-unit call.

[Regression test](../../scripts/verify-actor-point-forward.py) compares
fresh IDO output to the US and production images. MIPS execution checks
the post-dispatch read with clobbered registers and both link states for
all 256 slots. The isolated 32-bit native fixture checks forwarding in
512 cases each at -O0, -O2 and -O3.

Private relinking reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
