# 3077. Sequence effect transitions in `func_1507FC2C`

2026-12-15 · Game · `generated_AC030.c` · N438

The 157-word function at `0x1507FC2C` matches directly from C, including 17 relocation sites and a 72-byte frame. Its ROM range is `[0xAD0DC, 0xAD350)`. All 57,340 existing guard rows and the build profile are unchanged.

## Sequence lookup and state

The previous placeholder returned zero. The caller `func_1507FEA0` passes the actor in `a0` at `0x1507FF7C` and ignores the return register. It checks the child pointer before this call. The recovered function takes `u8 *actor` and returns void.

The state begins at offset `0x58` in the child reached through actor offset `0x31C`. A zero sequence selects zero flags. Otherwise the sequence and cursor select a byte through `D_80086BA0`. That byte indexes eight-byte entries in `D_8009B8B0`. Byte six holds the new flags. The compiler reproduced the original stack offsets when the sequence, cursor and entry declarations preceded the flag locals.

| Mask | Effect |
| --- | --- |
| `0x10` | For a nonnegative signed amount, write the scaled float at offset 8 of the block reached through actor offset `0x2D0`. This also runs when the flags have not changed. |
| `0x01` | Set or clear bit zero of the actor halfword at `0x2F8` on a transition. |
| `0x02` | Call `func_1000E7A0(1, 0)` on entry or `func_1000E8C4(1)` on exit. |
| `0x04` | On entry, advance `D_800D18C4`, selecting 21 from zero or wrapping from 23. Call `func_1000D96C` with the resulting value. On exit, pass the current value to `func_1000DE1C`. |
| `0x08` | Call `func_100109D0(actor)` only when the bit clears. |

The function writes the new flag byte after dispatch. The five Init callees and the sole Game caller were already exact and retain their bytes.

## Verification

- IDO compiled the complete file at `-O2 -g3 -mips2 -o32`. All 15 other functions stayed fixed. The original assembly, compiled body and both padding paths agree on code and relocation bindings.
- The layout-based padder omits 19 interior labels in the preceding `func_1507F640` slot. Restoring those labels at independently checked baseline offsets gave byte-identical objects. The production recipe already emits these labels. Fifteen GNU links verified the target at five placements.
- The focused suite passed 48 tests on the completed private build and again after installation. `test_game_sequence_effects.py` covers 1,032 cases each in retail MIPS and native 32-bit C. It checks the sequence-disabled path, all low-five-bit transitions, high bits, signed scaling, callback arguments and order, and the final flag write. Four deliberate instruction changes produced wrong results as expected. Three missing-memory cases verified the writes that precede a guest fault.
- Both project-tools checks passed. Hashes of 11,347 unchanged helpers and prior fixtures were verified. Unchanged broad suites were not rerun.
- One source file was compiled by ordinary production Make. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes across 720 owners stayed fixed. The independent link, full prediction and production ELF agree without exclusions. All seven deliberate image mutations failed the comparison.
- The image retained its size. Of 479 changed bytes, 477 are in the routine and 2 encode its new symbol size.

## Checkpoint

The production recount gives **5,039 / 5,527 (91.17%)** overall and **4,366 / 4,854 (89.95%)** in Game. Init remains at 492 / 492 and Debugger at 181 / 181. There are 488 differences and zero address drift. Reaching 5,251 matches requires another 212.

| Evidence | SHA-256 |
| --- | --- |
| Production ELF | `48572f597ba9fbdfea899a391d2ab9da2945ae9ebdc6471dc8543a4d5f341d02` |
| Private verification archive | `d635aec94dc5eb31afd884980905d69e0f7aab7950b813613c226fdf03e18e44` |

The sampled PC-port generated source contains empty bodies for the target, caller and five providers. Active host build provenance remains unverified. No host files, Release artifacts or saves changed. No gameplay claim follows from the fixture results.

Next inspect the 168-word slot for `func_150499A0` and its matrix caller `func_1503E3C4`. This candidate has no matching credit yet.
