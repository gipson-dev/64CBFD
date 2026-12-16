# 3100. Panel icon renderer

2026-12-15 · N462 · `func_151EEBE8` · `conker/src/game/generated_215960.c`

The former zero-return stub now emits the panel display list and selects its icon. **All 258 instructions match directly from C** across the 1,032 bytes at US ROM `0x21C098..0x21C4A0` (exclusive end). The patch ledger loses two obsolete omissions for the placeholder's argument stores. The recovered function needs no patches.

## Interface and behavior

`Gfx *func_151EEBE8(Gfx *commands, s32 icon)` takes a display-list cursor and a full word. At `0x151EC624`, `func_151EC3E8` loads the selected slot's icon byte into A1 in the call delay slot. It saves the returned cursor in S0. This preserves the interface recovered in [Note 2888](2888-game-record-hud-panel-guarded-match-20261205.md).

The routine sets white environment color with alpha from `D_800E0A94`. Texture `0x7FB` supplies a 48 × 32 RGBA16 panel. Two rectangles share this texture. The right rectangle starts at column 47 and reverses the horizontal step. Texture `0x887` supplies a 32 × 32 RGBA32 image used by two smaller rectangles. A failed load returns `0x80000000` and skips only that texture's commands. Both resource paths advance the cursor returned by the rectangle helper.

The cache compares the unsigned one-based icon key with the byte at `D_800E0C85`. The comparison happens before truncation. For example, icon 255 compares as 256 even when the stored key is zero. On a miss the routine loads resource 29, checks the unsigned icon against the number of complete 16-bit entries, and writes the selected value or zero to `D_8009013C`. It releases the table before storing the new key. A nonzero descriptor triggers a final pipe sync and a call to `func_151ED430` at (148, 96) with dimensions (1, 2), scale 1.0 and flags zero.

## Matching and checks

- The first source form matched instructions 0 through 196. Comparing the cached byte first, repeating the unsigned key expression and scoping the table to the cache miss recovered the original 152-byte frame and spill locations. IDO emitted all 258 words with 27 relocation sites.
- The raw compilation, assembly post-processing and padded object each changed only this function. The other 26 final functions and shared pools stayed fixed. Fifteen GNU links tested five placements. The compact object's two local helpers use compact addresses. Binding their symbols at the retail layout agrees with the padded and reference links.
- `tools/tests/test_game_panel_icon.py` compares US MIPS and native SDK32 C with independent command and event expectations for 240 cases each. These cover all four texture availability combinations, four alpha values, cache hits and misses, odd resource lengths, negative and oversized indices, release order, draw arguments and returned cursors. The tests intercept the image helper. Its rendering is still unresolved.
- Each of the isolated and installed runs passed 126 focused tests and caught 12 deliberate mutations. Both project tools checks passed. 11,369 existing helper and fixture fingerprints were verified. The standalone tools checkout retained its local changes.
- Ordinary production Make compiled one source. A follow-up dry run required no compilations. The private Make image, independently predicted ELF and production ELF agreed in full. The 821 changed bytes comprise 799 bytes of code and 22 of metadata (12 symbol-table bytes and 10 string-table bytes, including a two-symbol permutation). All 1,454 other objects, 5,947 other named functions, 189,088 protected bytes in 720 owners, conversion rows and the other 57,546 ledger entries stayed fixed.
- The scoped Graphify refresh covers the C owner and new test. It retains all 110,485 previous IDs and 33 interior annotations. The incoming call and nine outgoing call sites were checked. The sampled PC recompilation file has empty bodies for this function, its caller and all five helpers. Active PC build provenance remains unverified. Host source, Release output and saves were untouched. No gameplay or hardware validation was performed.

## Progress and next target

The production recount gives **5,062 / 5,527 (91.59%)** overall and **4,389 / 4,854 (90.42%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 465 differences, **189** more matches reach 5,251.

Next recover `func_151ED430` in the same source file. Its placeholder differs in 301 of 311 words. The US image has 23 direct calls across eight callers, including 14 sites in byte-exact routines. At those sites the 11-word windows from eight instructions before the call through two after it match the production image. The nine remaining JALs are absent from the current builds of `func_15043384`, `func_151EB06C` and `func_151EBB50`. The original helper uses a 200-byte frame. Both providers, `func_151ED29C` and `func_1510D0EC`, already match. Verify the four existing argument-store omissions before retiring them. No additional credit was taken for this target.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `fff27a7ab71efdd2a308d0cf3bd71a9bae3dbe5658582c32d068ac7e56af880e` |
| Private evidence archive | `c770b9a520bc770cd3df68554dacb006ba32272aeb9eae1a5e35ab5a79d5fd88` |
