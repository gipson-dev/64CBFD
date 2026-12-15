# 3088. Paired attachment trace callback

## Result

Replaced the three-word placeholder for [`func_150F706C`](../../conker/src/game/generated_124260.c) with a void callback taking the effect pointer. The complete 676-byte slot at 0x150F706C through 0x150F730F matches the US image at ROM 0x12451C. IDO produces all 169 words directly, including the 128-byte frame. The Makefile, patch ledger and conversion rows are unchanged.

## Dispatch and behavior

- The [constructor](3087-game-paired-attachment-match-20261215.md) passes 0x43 to the allocator. [`func_15149264`](../../conker/src/game/done/game_1765E0.c) uses the signed byte at +0x11 to dispatch through [`D_8008A4E8`](../../conker/asm/data/22EF80.rodata.s). The pointer at 0x8008A5F4, ROM 0x22F0B4, selects this routine at the indirect call at 0x151492B0. The retail Game scan found no direct JAL caller.
- The payload begins at +0x28. The owner pointer must be valid. A zero first word or mismatched identity byte expires the parent by writing -1 to the halfword at +0x0E. When `D_800C35EA` is 1, both children must exist before either receives code 3. This path skips the trace.
- Otherwise the callback snapshots the owner position with 46 added to Y, obtains the direction from `func_15145740`, scales the shared vector by 0.001 and passes a length of 5000 to `func_15081690`. It sets bit 0 at payload +0x74 even when a child is absent.
- A miss writes 3 to the red child first and copies that byte to the blue child. A hit copies the point to red then blue. Hit type 1 bypasses the opacity lookup. For other hits, `func_1506196C(target, 0)` below 255 selects the same codes as type 1. Otherwise the routine reloads the target for `func_1502EA98` and exchanges the two codes. Blue and red refer to the constructor colors. The visual interpretation of the codes remains unverified.

## Checks

- Both padding paths produced identical objects. The six neighboring functions retained their compact and padded bodies and relocations, including the constructor's 89 guards. The existing literal base at 0x800A1BB0 supplies the constructor extent followed by 0.001f and 5000.0f. All 12 callback relocations agreed across 15 GNU links at five placements.
- The [tests](../../tools/tests/test_game_paired_attachment.py) cover 720 MIPS cases and 432 native 32-bit cases. They check expiry, missing and aliased children, ordered writes, helper arguments, target reloads and the opacity boundary. The guest visits 168 instruction positions. The branch at word 95 executes the copy at word 96 and lands at 104 when taken. The other path jumps to the epilogue before word 103. The duplicate load at 103 is still checked byte for byte.
- The initial guest fixture omitted the three shared vector stores. After correcting its ordered write list and the duplicate-load coverage expectation, all 82 focused tests passed in the isolated and installed builds. Both rejected all 11 deliberate C mutations. Shared checks passed in the embedded tools and an isolated overlay that preserved the separate dirty checkout. Rechecked 11,357 unchanged helper and fixture fingerprints. Unchanged broad suites use prior receipts.
- Each Make build compiled one owner. The other 1,454 objects and 5,947 named functions stayed fixed. Both linked images matched the independent prediction without exclusions. The 504 changed bytes comprise 502 in the target and 2 in its symbol size. All 189,088 protected bytes across 720 owners matched. A follow-up dry run scheduled zero compiler invocations.

Production ELF SHA-256 `0a02eab4cda9610e50fe5da83d5708c1306210e8feb761d911f9f4e079bee770`. Private archive SHA-256 `afa8597344c0498758a7ba422d4e4bf4133dc47da3aaeea9c3d085af546bb04a`.

## Status and next work

Total **5,050 / 5,527 (91.37%)**, Game **4,377 / 4,854 (90.17%)**, Init 492 / 492 and Debugger 181 / 181. Zero address drift. Of 477 differences, 201 matches reach 5,251.

The sampled host output has empty bodies for the callback, dispatcher and four helpers. Active host provenance and gameplay remain unverified. No host source, Release artifacts or saves changed.

Next inspect [`func_1507D4F8`](../../conker/src/game_A9D90.c). Its 151-word slot differs at 147 words. Nine direct call sites include three in byte-exact callers. All five distinct providers are exact. Verify the signed index at the caller boundary before using the commented draft.
