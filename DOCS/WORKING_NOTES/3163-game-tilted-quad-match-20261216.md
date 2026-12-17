# 3163. Tilted quad in `func_1519108C`

December 16, 2026

The 884-byte callback at `0x1519108C` in `conker/src/game/generated_1BA1D0.c` now matches **221 of 221 words directly from C**. It replaces a zero-return stub. This brings the file to 55 of 61 exact functions. The ordinary production build reports **5,127 / 5,527 (92.76%)** overall and **4,454 / 4,854 (91.76%)** in Game. Init and Debugger remain at 492/492 and 181/181. Address drift stays at zero. Of 400 differing functions, another 124 matches reach the 95% threshold of 5,251.

## How the callback works

`func_1513DB00` reads the selector at actor offset `0x73`, sign-extends the view index and calls `D_80089E1C[13]` through `jalr` at `0x1513DC24`. The table word at `0x80089E50` (US ROM `0x22E910`) identifies the callback. There are no direct calls to it.

- `func_151D5D60` supplies a vertex buffer. Failure returns null immediately. A fresh allocation triggers two 64-byte copies from the actor template, with the view slot read again between copies.
- The callback projects the displacement in X and Z onto the selected view basis and scales it by `D_800BE9A8`. It multiplies the square root of the magnitude by the factor at actor offset `0x12C`, clamps the upper end to `D_800A8018` (π/2), then applies the tilt direction.
- `sinf` and `cosf` receive the same signed angle. The callback writes four positions and clears their flags, preserving texture and color fields. It returns the original buffer pointer.

## Verification

The first reconstruction matched 147 words. Preserving the operand order in the projection and loading the angle limit into a local yielded the complete match with a 104-byte frame. The source uses the existing IDO profile, three build stages and 13 ordinary relocations. The Makefile and guard ledger are unchanged. All five call sites resolve to exact functions.

The original, raw, padded, independent assembly and Make outputs agreed after binding. Fifteen GNU links covered five address placements. All 60 neighboring slots in the 20,160-byte owner remained fixed. The isolated Make build, independent original-code link, full image prediction and production build agree with no exclusions. Of 664 changed bytes, 643 belong to the callback and 21 to symbol and string tables. The image size stayed fixed. The checks preserved 1,454 other objects, 5,947 other named functions and 189,088 protected bytes. All eight image mutation checks detected the injected differences.

`tools/tests/test_game_tilted_quad.py` checks dispatch and direct entry, four view indices, both stack phases, allocation failure, reuse and fresh allocation. The second copy can see a changed destination and template. The trigonometry hooks check the exact angle bits and supply controlled results. The tests also change the view basis during the cosine call to verify later loads.

All 221 instructions were reached across 448 guest runs. Five deliberate changes to allocation size, branching, arithmetic and vertex stores were caught. The extracted C passed 28 cases each at `-O0` and `-O2`. Both the isolated overlay and installed suite passed 376 tests each. The shared-tools checks reverified 11,427 unchanged helpers and fixtures. The dirty sibling checkout was left intact.

The sampled `64CBFDOGL` drawroot file still contains empty bodies for this callback and its dispatcher. The active host build's provenance remains unverified. No host changes, Release build, save access or gameplay claim follow from this match.

- Production ELF SHA-256 `18e444dd10b82b24446334205dd3939b6619e1f29b92a2878b64c93e8fed4a57`
- Private evidence archive SHA-256 `982a2152cf8544df160b2dc015f9893c30b2c70b7a95c64656e1d7ae2028e857`

## Next

Slot 5 in the same table points to `func_1518E73C`. It uses a related projection, a different tilt field and integer angle conversion. All five outgoing call sites already have exact providers. The ribbon work on `func_15197148` remains private as described in [Note 3162](3162-game-dual-point-endpoint-quad-match-20261216.md).
