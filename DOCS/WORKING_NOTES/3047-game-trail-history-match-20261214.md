# 3047. Trail history in `func_151D197C`

2026-12-14 · Game · N407

[The C callback](../../conker/src/game/generated_1FA770.c#L1311) replaces a zero-return placeholder that differed in 183 of 199 words. IDO emits all **199 words** directly. The slot occupies `0x151D197C` through `0x151D1C97` (ROM `0x1FEE2C` through `0x1FF147`). The 72-byte frame, function addresses and compiler profile are unchanged. No new guards, relocations or padding were needed.

## What the callback does

[The setup routine](../../conker/src/game/generated_1FA770.c#L1254) requests action 6, a 32-byte configuration and 25 samples of 40 bytes each. The [dispatcher](../../conker/src/game/generated_174BF0.c#L88) calls `D_8008A284[6]` when flag `0x10` is set and the actor is still active. The table word at ROM `0x22ED5C` maps to `0x8008A29C`. The call at `0x15147898` consumes an `s32 (*)(u8 *)` result. Returning zero would expire the actor. This callback returns one.

The pointer at actor offset `0x94` selects the circular sample array. The pointer at `0x98` selects the configuration. The callback refreshes the scale from a linked owner when present. With at least two samples, it walks backward from the newest one, trims the segment that crosses the length limit and retires older samples. A second pass updates widths and byte intensities through the oldest retained sample. When both flag bits `0x01` and `0x08` are set, it also writes the low byte of six times the signed lifetime to the configuration.

The native build initializes the two shared floating-point locals explicitly because GCC cannot infer that clipping only reduces the count. It also bounds the unsigned conversion so invalid inputs produce the guest's low byte of `0xFF`. The IDO build preserves the original conversion sequence.

## Verification

- **Object and dispatcher** — Both padding paths agreed with the original substitution across the entire object. All 51 neighbors and all 510 existing guard rows for this file stayed fixed. Five independent GNU links reproduced the slot. Checks rejected 199 single-word mutations and three changes to the table, call or return test. All 100 dispatcher words match.
- **MIPS** — The original, raw and padded streams passed 502 profiles each, including 278 through the dispatcher. The tests covered 1,506 executions, 1,083 interrupted runs and nine deliberate mutations. They reached 197 instructions. Zero-based words 107 and 168 are skipped copies.
- **Native** — Each of 224 vectors ran directly and through the C dispatcher at three optimization levels with strict aliasing and UBSan traps. All 1,344 runs passed. All 27 altered builds triggered the expected failures.
- **Replays** — Seven focused tests passed in the embedded tools and again in an isolated overlay of the sibling tools. The checks fingerprinted 11,205 unchanged helpers and fixtures. Prior broad suite results were reused.
- **Build** — The private and production Make builds each compiled only this source file. The production ELF agreed with the independent link and prediction across the entire file. Of 580 changed bytes, 578 were in this function and 2 in metadata. ELF size, the other 1,454 objects, 5,947 other named functions, all 189,088 protected bytes across 720 data owners and the conversion rows stayed fixed.

Production ELF SHA-256 `aa29c14f5526ac743014725759b58321b788205bc40ce617d4905ccabf509b00`

Private evidence archive SHA-256 `6f3949457f8c5fcd10fb228aada29a5abc1280e764676732a73d386bca865c09`

The scoped graph refresh covers the source, focused tools and the registered call. The sampled PC-port scene still contains an empty stub. Its use by the active host build remains unverified. No PC-port files, Release artifacts or saves changed. These checks establish the decompilation match. Gameplay and hardware behavior remain untested.

## Progress and next function

Total **5,007 / 5,527 (90.59%)**. Game **4,334 / 4,854 (89.29%)**. Init remains **492 / 492** and Debugger **181 / 181**. Zero functions have address drift and 520 still differ. **244 more** matches reach the 95% threshold of 5,251.

Nine zero-return placeholders remain in this file. [`func_151CDB94`](../../conker/src/game/generated_1FA770.c#L211) differs in 138 of 163 words and has a 24-byte frame. The same dispatcher reaches it through `D_8008A284[7]` at ROM `0x22ED60`. The pointer and dispatcher match the original. The slot has no direct calls in either direction. Check the signed count at `0x2C`, the index at `0x2E` and the data at `0x94` before choosing record types. This inspection adds no matching credit.
