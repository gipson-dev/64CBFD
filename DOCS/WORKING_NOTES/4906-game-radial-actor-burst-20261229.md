# Game radial actor burst

[emitRadialActorBurst](../../conker/src/game/generated_DC360.c#L32) (func_150AEEB0) emits 133 of 196 words directly, up from 124 in [Note 2962](2962-game-actor-burst-match-20261210.md).

Declaring the six floating-point temporaries before the render record moves that record from sp+0xD4 to sp+0xBC. Words 33 through 41 match directly. Word 148 uses the same offset but still needs a guard for register selection. The compiler frame remains 304 bytes, so the render record is still 16 bytes lower in memory than in the 288-byte retail frame. All 13 raw relocation sites and the other function in this object are unchanged.

The [regression](../../scripts/verify-radial-actor-burst.py) checks both caller sites, the nine stores, the render pointer passed to the factory, all 63 guard entries and the linked US bytes. The private Note 2962 harness used the new raw render location. Retail, raw and fitted MIPS each passed 622 cases and reached 193 instructions. Three divide traps were unreachable. The connected replay passed 146 cases per stream with both original callers, the factory and memcpy. RNG, sine, allocation and sound were modeled. Native tests passed 437 cases each at -O0, -O2 and -O3.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
