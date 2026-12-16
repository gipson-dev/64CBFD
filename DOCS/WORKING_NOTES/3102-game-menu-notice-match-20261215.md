# 3102. Menu notice callback

2026-12-15 · N464 · `func_151EBB50` · `conker/src/game/generated_215960.c`

The callback replaces a zero-return placeholder. All **394 words** match directly from C across the 1,576-byte US ROM range `[0x219000, 0x219628)`. The word-patch ledger and conversion counts are unchanged.

## Dispatch and rendering

`func_151E8620` passes a display-list cursor through `D_8008FFC0[11]` at `0x151E8654` and uses the returned cursor. The table entry at `0x8008FFEC` equals the original pointer at ROM offset `0x234AAC`. The 25 outgoing calls reach five byte-exact helpers.

The function clears the screen using the current bounds. If `D_80000300` is zero it returns the cursor from the clear. Otherwise it appends the setup list and reads the timer again. Retaining the initial unused fade calculation, both clamp checks and the signed subtraction reproduces the original instruction order.

| Timer | Visible commands and state |
| --- | --- |
| Below 240 | Scale line 142 up to 1.5, fade red text after 180 and reset the scale. |
| 240 through 539 | Draw a quarter-opacity background, title and lines 129 through 141. Draw resource 0x89C with 16-pixel tiles and restore both dimensions to 32. |
| 540 onward | Draw red-tinted resource 0x85D with 64-pixel intensity tiles. Restore 32-pixel dimensions and RGBA32 format. |

Both image paths leave the new resource ID in the shared descriptor. The 12-byte descriptor now names its dimensions, format and texel size. The two bytes at offset four are preserved.

## Verification

- IDO produced a 112-byte frame and 83 relocation sites. The raw, processed and padded outputs agree with the original after binding. All 26 neighboring functions and the data pools were unchanged. Fifteen GNU links checked the three layouts at five placements.
- `tools/tests/test_game_menu_notice.py` checks 108 cases each against the original MIPS and native SDK32 C. The clear helper changes the timer to exercise the second read. Fixtures check call order, text indices, scale bits, display-list words and cursor, descriptor state during draws and after return, and untouched storage.
- All 133 focused tests passed in the isolated overlay and installed tree. Each detected 12 deliberate mutations. Both tools checks passed. Hashes verified 11,371 shared helpers and prior fixtures. Earlier broad suites were reused.
- The independent image prediction, isolated Make and ordinary production Make agree across the whole ELF. The 1318 changed bytes comprise 1263 code bytes and 55 metadata bytes. Symbol order accounts for two name swaps. Only this function changed size. No image ranges were excluded. All 1,454 other objects, 5,947 other checked function bodies and 189,088 protected bytes stayed fixed. A follow-up Make plan scheduled zero compilations.
- The scoped Graphify check retained all 110,516 existing node IDs and the 33 audited interior annotations. It checked the indirect call and all 25 outgoing sites. The sampled PC recompilation source has empty bodies for the callback, dispatcher and five helpers. Its active build provenance remains unverified. No host source, Release output or saves changed. These tests do not establish gameplay or hardware behavior.

## Progress and next target

The production recount gives **5,064 / 5,527 (91.62%)** overall and **4,391 / 4,854 (90.46%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 463 differences, **187** more matches reach 5,251.

Next recover `func_151EB06C` in the same file. Slot 0 of the same callback table points to it at ROM offset `0x234A80`. Its placeholder differs in 542 of 561 words. Of the 33 outgoing calls, 30 reach exact helpers. Check the contracts for `func_151E89A0`, `func_150900F0` and `func_151EA15C` separately. This screen adds no matching credit.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `e03b66e4e51279356a8d56d307e6ac66ed58ee1ffad75ef82c582714649794fa` |
| Private evidence archive | `db5754dc90806e2b45d45237236fd575ace225453e50cd42d342e091a2752b62` |
