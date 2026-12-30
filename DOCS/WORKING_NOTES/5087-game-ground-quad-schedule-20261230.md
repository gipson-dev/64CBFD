# Game ground quad scheduling

[projectGroundQuad](../../conker/src/game/generated_13AE20.c#L59)
updates the surface projection described in [Note 3536](3536-game-ground-quad-match-20261220.md).
IDO folds a jump after the height rejection. The 14 words at indices
120 through 133 now match directly, including the slope arguments.
The compiler matches 367 of 423 words. The 224-byte frame and all
29 relocation sites are unchanged.

The [native check](../../tools/tests/game_ground_quad_1510da84_native.py)
checks both callback pointers at ROM offsets 0x230EA4 and 0x230EAC,
the literal pool, each residual guard and its relocation, and the raw
instruction schedule. Six consecutive calls at -O0, -O2 and -O3 exercise
both sources, vertex banks, opacity, fallback and visibility.
The [guest check](../../tools/tests/game_ground_quad_1510da84_guest.py)
compared 1,024 raw and retail cases and rejected a missing visibility
clear. The helpers are simulated. No gameplay run is claimed.

The primary unit retained all four neighboring functions. Private padding
and linking reproduced the object and ELF. Focused Make retained all
1,475 object hashes, ELF, binary, map and progress CSV. The complete US
ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The PC port uses separate generated code. No port or Release files changed.
