# Game piece motion and fade direct match

[updatePieceMotionAndFade](../../conker/src/game/generated_1A7260.c#L133) (func_1517A1EC) emits all 106 words and five relocations directly with a 24-byte frame. All 15 guards from [Note 2436](2436-game-piece-update-fade-guarded-match-20261114.md) are gone.

Scope both random temporaries to horizontal damping. Load the timer and opacity into signed locals before their wrapping subtractions. Return early if a visible piece has no retirement code or its two nibbles differ. Otherwise the piece retires. Both compiler profiles preserved the other ten raw functions and bindings.

The [regression](../../scripts/verify-piece-motion-fade.py) compares the raw and fitted callback, ELF, US bytes, dispatcher window and descriptor entries 8, 12 and 89. Guest tests covered 2,477 valid cases, 22 zero-divisor prefixes, 144 dispatcher cases, 92 access cuts and four mutation checks. They reached 104 words. The tests stop before zero division and do not claim hardware exception behavior. The five-word dispatcher window uses modeled helpers. Native tests passed 1,376 cases per profile at -O0, -O2 and -O3 with undefined behavior checks and rejected six mutations. Global aliases and zero divisors are excluded from native cases.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
