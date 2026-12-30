# Game type 91 emitter direct match

[emitPointPaletteParticles](../../conker/src/game/generated_209B50.c#L135)
is the type 91 particle callback `func_151DC97C`. Comparing the palette
flag explicitly with zero recovers IDO's retail register allocation.
All 280 words and 34 relocations match with a 304-byte frame. The slot
includes one additional padding word. All 30 guards were removed.

The [regression](../../tools/tests/test_game_type91_particles.py) now
requires zero guards and checks the compiler output, all seven float
literals and relocation bindings against the fitted and linked code.
The fixture checks slot 91, its caller and the palette paths. It passed
1,939 guest cases and 253 native cases each at -O0, -O2 and -O3.
Four break instructions were outside guest coverage. These fixtures
simulate helper calls and do not establish gameplay behavior.

Both neighboring functions stayed unchanged. Private padding and linking
reproduced the baseline object and ELF. Focused Make retained all 1,475
object hashes, ELF, map, binary and progress CSV. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
No PC port or Release files changed.
