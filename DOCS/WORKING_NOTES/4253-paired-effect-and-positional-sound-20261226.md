# Paired effect and positional sound

## Game

In `createPairedEffect` (`func_151994B8`), the payload pointer now lives in the block after both attachment points have been transformed. The allocation reserves 0x158 bytes before caller extras. The initialized payload copy remains 0x154 bytes. The compiler now emits the twelve [previously guarded words](3109-game-paired-effect-constructor-match-20261215.md) at +0xCC through +0xF8 in retail order.

The 223 words and eight relocations match. Only the text and function digests changed in the shared owner manifest. The old and new checks each rejected the opposite object. The 68 neighboring functions and all relocation records stayed unchanged.

## Init

`dispatchPositionalSound` (`func_10010E78`) stores the returned gain in the unsigned result variable before multiplying by the volume. The nonzero gate precedes narrowing to 16 bits for dispatch. Both compiler profiles changed only the multiply at +0x50, removing the [original guard](587-init-fixed-point-parameter-wrapper-match-20260930.md). All 46 words and four relocation sites match.

## Verification

- `python3 -B -m unittest tools.tests.test_game_effect_constructor` passed the linked checks including four caller sites and 408 guest and native fixtures.
- `python3 -B scripts/verify-positional-sound.py` passed 600 direct and 600 caller cases with controlled gain and sound services. Native 32-bit tests passed 393,216 cases per profile at -O0, -O2 and -O3 and rejected four mutations.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Init reaches 429 of 492 (87.20%). Game reaches 4,005 of 5,246 direct matches (76.34%). Overall, 4,608 of 5,919 match directly (77.85%). The remaining 1,311 guarded functions use 93,085 rows.
