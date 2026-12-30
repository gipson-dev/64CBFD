# Game effect handle scheduling

[func_1502C1A4](../../conker/src/game/generated_58F80.c#L322) now
stores the newly created handle before branching past disposal. The
explicit jump to the end of the creation block gives IDO a scheduling
boundary. IDO removes the jump itself, leaves the branch delay slot
empty and fixes the four branch distances. It emits all 119 words with
14 bindings and a 72-byte frame. The four remaining guards from
[Note 2840](2840-game-actor-effect-handle-match-20261202.md) reorder
the low halves of independent address calculations at words 15 to 18.

## Verification

A private replay used the [guest cases](../../tools/tests/game_actor_effect_handle_1502c1a4_guest.py)
with retail, raw compiler, private padded and baseline production code.
All 2,840 cases passed across the four streams. The caller window
at 0x1501932C passed 16 executions. The retail and two fitted streams
also agreed across 1,626 fault-prefix executions. The [native fixtures](../../tools/tests/game_actor_effect_handle_1502c1a4_native.py)
passed 2,840 cases per profile at -O0, -O2 and -O3 with nine negative
controls. These runs model the providers. No gameplay test ran.

Both owner profiles retained the other 37 functions and bindings.
The private object and ELF matched baseline. Focused Make preserved
all 1,475 production object hashes, the ELF, map, binary and progress
CSV. All 5,919 converted functions matched with zero drift. The
67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
