# Point particle factory matches directly

[emitRandomizedParticlesFromPoint](../../conker/src/game/generated_17CAF0.c#L1342) (func_15152520) matches all 213 words and 16 relocations. The [single direct caller](../../conker/src/game/generated_1C0B10.c#L77) at 0x151937DC passes a 120-byte payload, a mode byte and an extra word.

Declaring the descriptor pointer before the contiguous scratch object puts the state at sp+112 and descriptor at sp+164 in the 256-byte frame. The wrapper copies 56 bytes, spanning the 52-byte state and first four descriptor bytes. Keep both in the same object. Writing the randomized terms as base + range * draw recovers the retail floating-point register and operand order. These changes remove all 66 guards.

## Verification

Run `python3 -B scripts/verify-point-particle-factory.py` from the repository root after linking. The test checks fresh IDO output and relocation equality, binds the fitted bytes against the ELF and US image, then executes the factory with the linked wrapper and memcpy.

All 192 guest cases passed, covering 209 non-trap instructions and all 43 wrapper and copy instructions. Four division traps are byte-checked. The oracle compared 732 spawn calls and 504 complete copies, including descriptor mutations and allocation failures. The native harness passed 352 cases at each of -O0, -O2 and -O3 with UBSan. All ten negative controls failed as intended in each profile. These fixtures model external providers and do not establish live gameplay behavior.

The private 41-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,488 guard rows cover 1,038 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
