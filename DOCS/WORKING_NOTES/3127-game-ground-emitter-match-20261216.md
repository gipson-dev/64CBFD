# 3127. Ground effect emitter at `func_150E4550`

December 16, 2026 · US Game · N491

## Callers and dispatch

The two matching callers obtain their triangles differently. [Terrain scatter](../../conker/src/game/translation_units/111670_ground_scatter.c) passes the terrain triangle with mode 0 and slot 255. [Script command 9](3126-game-record-ground-effect-match-20261216.md) passes a pointer array for its transformed vertices when present, mode 1 and slot 0. The original call at `0x150E2898` in `func_150E1D14` supplies mode 1, a null triangle and slot 255. That third caller still has a placeholder. Its retail call is evidence for the argument contract only.

The emitter takes three floating-point coordinates, mode, surface kind, a triangle pointer and slot. It removes bit 15 before indexing the 20 eight-byte styles at `D_800A1070` and restores it only on a nonzero secondary effect ID. A nonzero image selects a random size from the style and applies the mode scale. Image 19 always takes the fixed quad path. Other images use the indirect constructor when the triangle exists and a regular quad otherwise.

A nonzero mode enables a separate signed remainder draw against the chance byte. Success raises Y by 20 for the position callback. The result writes 100 or 0 at the selected 28-byte record's status byte, except that slot 255 suppresses the write. A nonzero sprite ID also initializes a 168-byte request, sets the mode dimensions and truncated coordinates, fills the vertex colors and submits it with lifetime one.

## Verification

- The shared scatter translation unit keeps the existing two callers intact. All eight neighboring functions retained their bytes and relocations. The old three-word placeholder gave way to 246 words in a 280-byte frame. IDO 5.3 matched 244 directly. Expected-word guards exchange the independent style reload and slot sentinel setup at words 169 and 170. No relocation, insertion or omission was needed for the exchange.
- All 20 relocations matched the independently assembled routine across five link placements. Four invalid word and relocation inputs were rejected.
- The test matrix covers all 20 styles, three modes, both triangle states, both slot policies, both high flag states and signed draws of -1, 0, 99 and 100. Retail and raw compiler output each passed 1,920 cases. Both trapped on a synthetic zero range. The real style table has a positive range wherever the image is nonzero. The trap case was confined to the guest.
- A change from modulo 100 to modulo 101 survived the initial matrix. Adding 100 to the draws caught it. All ten deliberately changed instructions now fail. Both native 32-bit builds passed 1,920 cases each under undefined-behavior checks. The tests compare all 168 request bytes before the vertex callback and check that its write reaches the submitter. The helper calls are controlled. No visual or gameplay acceptance is claimed.
- In 80 additional paired runs the original script selector executed directly into the original and raw compiled emitter. The classification callback supplied each style with and without the high bit. Both null and transformed triangles were tested. The downstream call sequence and final memory agreed, including all three transformed vertex pointers when forwarded. The original secondary routine reads a non-null packet as three vertex pointers, so its mode alone cannot determine whether the packet exists.
- The overlay and installed suites each passed 230 tests. Both project tools checks passed with 11,396 unchanged helpers and fixtures verified. Normal Make compiled two inputs. The other 1,454 objects and 5,947 named functions were unchanged. The independently predicted ELF matched with zero exclusions. The 825 changed bytes comprise 787 code bytes and 38 symbol and string bytes. All 189,088 protected bytes across 720 owners matched. No further compile was scheduled.
- ELF SHA-256 is `f7e27ff18ddd068f3dd8bd1ab6400dfe8513982c489c8d18a18434bfd1a61c34`. Private qualification archive SHA-256 is `8b25f004dbf3582ddf5d525ce0ef9914f06f0479f57ce3fd2d949ab97fcdba9e`.

## Checkpoint

The installed recount is **5,091 / 5,527 (92.11%)** overall and **4,418 / 4,854 (91.02%)** in Game. Init remains 492/492 and Debugger 181/181. There are 436 remaining differences and zero address drift. Reaching 5,251 requires 160 more matches.

Six of the nine slots in `generated_111670` match. Next inspect the 469-word secondary effect at `func_150E4E04`. Check the high flag separately from the effect ID, then verify the position, mode, triangle and slot against the caller. Its placeholder remains in place and receives no credit here.

The sampled PC-port drawroot output still contains empty emitter and secondary effect stubs. Active build provenance remains unconfirmed. The host source, frozen Release, saves and separate tools working tree were left untouched.
