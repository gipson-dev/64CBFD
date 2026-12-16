# Interpolated quad builder `func_1519C56C`

2026-12-16 · N475 · [C owner](../../conker/src/game/generated_1C2C60.c) · [Tests](../../tools/tests/test_game_interpolated_quad.py)

The linked US slot from `0x1519C56C` to `0x1519C910` matches all 233 words. The previous return-zero placeholder differed in 215 words. This adds one match.

## Interface and geometry

Slot 26 of `D_80089E1C` contains the callback address at `0x80089E84`, ROM offset `0x22E944`. In the original dispatcher `func_1513DB00`, the unsigned byte at object offset `0x73` selects the table entry. The JALR at `0x1513DC24` passes the object and a sign-extended 16-bit view. The current dispatcher remains a stub.

The callback requests 64 bytes from `func_151D5D60`. A missing buffer returns null before the camera lookup. For a fresh buffer, two calls to `memcpy` initialize both halves from the template at object offset `0xC0`. The second call reloads the per-view pointer.

The start and target vectors begin at offsets `0x34` and `0x40`. The callback interpolates the endpoint using the factor at `0x30`, then subtracts the start again. Keeping both operations preserves single-precision rounding. The closest point on the segment and the camera position define the second vector of the cross product. A zero cross product produces zero lateral offset. Otherwise the width at `0x2C` scales the normalized vector. The callback writes four positions and clears four flags, retaining the remaining template attributes. It returns the first vertex.

## Matching and verification

- The complete owner compiled with its existing IDO profile. All 68 other functions, the three-float pool and the five target relocations were verified. The [owner manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) now pins the recovered body and the shifted compact offsets.
- IDO emitted 232 words and a 144-byte frame. Four [checked rows](../../conker/retail_word_patches.us.csv) preserve 228 words directly. Two adjust the null and zero-vector branch distances. The other two keep the multiply interlock, move the unconditional branch and copy the first X load into its delay slot. The branch skips the shared load so each path still reads X once at that point. Both padders rejected every stale expected word and agreed on the final 233 words.
- Fifteen GNU links checked five placements. The owner verifier rejected changes to 128 pool bits, 232 target words, one word from each neighbor and five relocations, as well as the two swapped profiles.
- The guest compared the compiler and retail instruction streams at different stack alignments. The tests covered every retail instruction, signed view boundaries on allocation failure, cached and fresh buffers, changes between copies, interpolation outside the unit interval and degenerate segments. The 32-bit native harness checked 24 cases against the guest, including all bytes of both buffers. The fixtures model the helpers. The linked comparison checks their actual slots.
- The isolated and installed suites each passed 164 tests and detected 16 deliberate mutations. Both tools environments verified 11,380 unchanged helpers and prior fixtures.
- One production compilation yielded the exact predicted ELF and private link map. All 675 changed bytes were accounted for, including 673 code bytes and 2 function-size bytes. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. There were no whole-image exclusions and no pending compiler invocations.
- Production ELF SHA-256 is `4127a4c472327c202cbd71545769258975def623dea6db9526fe8bfa176e2630`. Private archive SHA-256 is `7749158519f826e63fe3778e0f1ed0dace3a1e85c9c777cbb9ae50ff92bd6f64`.

The production recount gives **5,076 / 5,527 (91.84%)** overall and **4,403 / 4,854 (90.71%)** in Game. There are 451 remaining differences and zero address drift. Another **175** matches reach 5,251.

The sampled PC output contains empty bodies for this callback, the dispatcher and the three game helpers. Its active build provenance remains unverified. No host files, Release artifacts or saves changed.

## Next

Recover `func_1513DB00` in [game_169510.c](../../conker/src/game_169510.c). It differs in 294 of 295 words. Its 12 direct call sites lead to exact providers. The US ROM and ELF both contain its address at `0x8008BA60`, `0x8008C384` and `0x8008C628`. Trace those registrations and check the display-list cursor, object and signed view arguments. Keep the dispatcher uncredited until it passes its own linked checks.
