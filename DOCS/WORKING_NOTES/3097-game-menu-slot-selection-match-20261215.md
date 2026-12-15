# 3097. Menu slot selection and insertion

2026-12-15 · N459 · `func_151E24F0` · `conker/src/game/generated_20AE20.c`

The zero-return placeholder now implements `s32 func_151E24F0(s32 *output)`. The full 836-byte US slot at `0x151E24F0` matches after checked normalization. **109 of 209 words match directly** at retail addresses. The ledger adds 100 instruction corrections and two relocation guards. This is a guarded match.

## Behavior and caller evidence

The menu entry must have type 8 and the enable flag must be set. The routine counts nonnegative entries in the first four slots and masks out their IDs. Duplicate entries still increase the count. With one occupied slot, only a connected free ID qualifies. With two, the routine checks that a connected free ID exists, then takes free IDs in ascending order. The two paths share the count but differ in their writes.

- With an output pointer, the function writes IDs as 32-bit integers and leaves the global tables unchanged.
- With a null pointer, it clears both result bytes before the gate. It shifts two overlapping byte ranges in descending order from index 16 and records inserted IDs, copied data, destination indices and marker 10.

| US call site | Argument and result | Current caller |
| --- | --- | --- |
| `0x151E2070` in `func_151E1744` | Stack + 0xA8, count copied to s3 | Retail evidence only |
| `0x151E2BA4` in `func_151E2834` | Null, result stored at `D_8008FD70` | Retail evidence only |
| `0x151ECCA8` in `func_151EC648` | Stack + 0x8C, branch on zero | Exact assembly |

No caller changed. The recovered routine makes no calls. The tests assume nonnegative slot IDs are in the retail range 0 through 3.

## Why the guards are safe

The compiler emits all 209 instructions with a 64-byte stack frame. No instructions were inserted or removed. A paired register check followed all control-flow edges with delay slots and intersected known equalities at merges. It checked every operand after accounting for independent scheduling at word indices 47–49 and 142–144. The increment does not feed the store or mask copy. Both moves execute on either branch outcome without changing the condition. Seven changed-instruction controls and a stale guard were rejected.

A separate link test exposed a carry error in the first padded candidate. The two high halves for `D_8008FE44` and its end were emitted before their low halves in reverse order. At a low address of `0x7FFC`, adding four crosses the signed low-half boundary. Two guards at offsets `0x84` and `0x88` bind the end to the existing symbol `D_8008FE48` with no residual addend. The linked symbol difference is checked. Six of the 102 rows carry relocations, including this pair. All 32 relocation sites remain present.

Raw, corrected and independently reconstructed layout objects passed 15 GNU links across five placements. The layout comparison replaced only the old 12-byte stub and its slack. The other 59 functions and normalized pools in the object stayed fixed.

## Verification and progress

- The new `tools/tests/test_game_menu_slots.py` checks 232 cases against an independent model using retail MIPS and native C. Private runs also compared the raw compiler output, actual Make capture and padded code against the original write sequence and memory. All 113 focused tests passed in both environments. All 12 deliberate C mutations failed as expected in each.
- Embedded tools and the isolated sibling overlay passed their checks. 11,366 unchanged helper and fixture fingerprints were checked. The standalone tools checkout retained its local changes.
- The ordinary production build used one compiler invocation. A second dry run needed none. The complete production ELF equaled both the private Make result and independent prediction. All 665 changed bytes are accounted for by 663 code bytes and 2 symbol-size bytes. No growth, symbol permutation or excluded ranges. The other 1,454 objects, 5,947 other named functions, 189,088 protected bytes across 720 owners, conversion rows and 57,444 existing guards stayed fixed.
- The read-only host snapshot contains empty bodies for the routine and its three callers. Active PC build provenance remains unverified. No host source, Release output or save changed. These checks establish the decompilation result only.
- The scoped graph refresh covers the owner and regression test, distinguishing the one current call from two retail-only calls. It preserves all 110,380 prior IDs and 33 interior annotations.

The production count is **5,059 / 5,527 (91.53%)**, including Game **4,386 / 4,854 (90.36%)**, Init 492 / 492 and Debugger 181 / 181. Address drift is zero. Of the 468 remaining differences, **192** more matches reach 5,251.

The next candidate is `func_151EADFC` in `generated_215960.c`. It differs in 154 of 156 words. Check both calls from `func_151EB06C` and the calls to `func_1510D0EC` and `func_151E86E4` before adoption. It has no matching credit.

| Local verification artifact | SHA-256 |
| --- | --- |
| Production ELF | `c8e32b04e0f97b9852f69b2d3786d722fb15e08f9caf9c14a637fb0646a9c4bd` |
| Private evidence archive | `73e31bbd5ad62652e994d8ee2140946ed7acd113b248aab6d6e0e56ff8ca4c63` |
