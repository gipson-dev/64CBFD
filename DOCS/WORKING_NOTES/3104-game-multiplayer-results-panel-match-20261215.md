# 3104. Multiplayer results panel

2026-12-15 · N466 · `func_151EA15C` · `conker/src/game/generated_215960.c`

The former zero-return placeholder differed in 804 of 808 words. The recovered C matches all **808 words** at retail addresses before padding. The function covers US ROM `[0x21760C, 0x2182AC)` and uses a 344-byte stack frame.

## Callers and behavior

All three caller windows are byte-exact. Each supplies a display-list cursor and consumes the returned cursor.

| Caller | Call site | Starting Y | Alpha | Paused |
| --- | --- | --- | --- | --- |
| `func_151EB06C` | `0x151EB90C` | 133 | `D_8008FDCC` | 1 |
| `func_151EB930` | `0x151EB94C` | 106 | `D_8008FDCC` | 0 |
| `func_151EC648` | `0x151ED058` | 106 | 255 | 0 |

- Modes 11 and 12 skip the panel while paused. Otherwise they draw only active slot icons at 18-pixel intervals starting at Y 72.
- The full panel skips inactive slots, status 10 and team zero in mode 8. It draws headings once, on the first visible row. Texture failure returns the cursor after any commands already submitted.
- The percentage uses a signed numerator and a positive denominator. The paused path reads the live player field at offset `0x1AA`. The other path uses the saved row. Division truncates toward zero, with a ceiling of 9,999. A nonpositive denominator produces zero.
- The text helper receives a format pointer. The declaration and corresponding casts changed in this owner. The definition in `game_70200.c` and declarations in `generated_20AE20.c` and `generated_FC5F0.c` still spell the format address as `s32`. The two representations occupy the same 32-bit o32 argument register. Standardizing the declarations across translation units remains open. Six neighboring C bodies have cast-only edits and retain identical instructions and relocations. All 22 outgoing calls in the recovered routine reach six exact helpers.

## Relocation check

IDO addresses the four bytes at `D_8008FE44` and their end at `D_8008FE44 + 4`. The compact relocation stream pairs the high and low halves by relocation order. The padder emits them by instruction address. With the array placed at `0x80457FFC`, that initially assigned the upper half for the end to the start as well.

Two checked relocation entries at offsets `0x1B8` and `0x1C0` use the original end symbol `D_8008FE48` and remove the redundant four-byte addend. No instruction scheduling or register corrections were needed. The independent check pairs the original relocations separately and keeps the end exactly four bytes beyond the start. All 15 GNU links at five placements agree with their expected bindings. The function has 106 relocations and no insertions or omissions.

## Verification

- The MIPS interpreter and native SDK32 fixture agree across 142 cases on calls, arguments, command words and the returned cursor. The linked test also checks all three caller spans and both end-address relocations.
- The isolated and installed suites each passed 140 tests. Both rejected all 16 deliberate mutations. The menu-notice fixture now accepts the same text pointer as the owner. Both tools checks passed and 11,372 unchanged helper and fixture files were fingerprinted. The sibling checkout remained untouched.
- The isolated Make, independent full-image prediction, reference link and ordinary production Make agree. The ELF changed in 2686 bytes, comprising 2640 code bytes and 46 metadata bytes. The metadata accounts for 24 symbol-table bytes and 22 string-table bytes. No ranges were excluded. All 1,454 other objects, 5,947 other checked function bodies and 189,088 protected data bytes stayed fixed. The subsequent Make plan schedules no compilations.
- The scoped Graphify refresh retains all 110,560 prior node IDs and 33 audited interior annotations. The sampled PC recompilation file has empty bodies for the panel, its three callers and six helpers. Active host build provenance remains unverified. No host files, Release artifacts or saves changed. Gameplay and hardware behavior were not tested.

## Progress and next target

The production recount gives **5,066 / 5,527 (91.66%)** overall and **4,393 / 4,854 (90.50%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. With zero address drift and 461 differences, **185 more** matches reach 5,251.

Next recover `func_15043384` in `conker/src/game_70200.c`. Its placeholder differs in 404 of 415 words. All three direct callers match. Of its nine outgoing call sites, three target the still-different helpers `func_150428D4` and `func_150417AC`. No credit was taken for that work.

| Local artifact | SHA-256 |
| --- | --- |
| Production ELF | `72a7fe53a0257030c408e4045aa7c977db43bf78f64c1e91f2127de555f1f15b` |
| Private evidence archive | `d5357c3fc7a44a9a3a229813732e1caa587ca904132cbbfe202c4a7b18886562` |
