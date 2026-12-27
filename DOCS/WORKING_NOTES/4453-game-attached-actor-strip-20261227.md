# Attached actor strip update

[updateAttachedActorStrip](../../conker/src/game/generated_1D92F0.c#L438) (func_151ACB60) now matches all 13 words directly. Secondary walker func_151671E8 invokes column 48 through descriptor offset 4 (US image offset 0x23092C). The callback follows the node's actor at +0x1C and state at +0x31C. It calls func_151AE3A8 only when a strip is attached at +0x9C. The pointer types follow that helper and reuse its strip definition.

An IDO-only discarded conditional keeps the input live across the call. This is an explicit compiler hint, with no new gameplay condition. Removing it in a control compile changes only the delay slot at +0x20 from sw a0,24(sp) to nop. The production source needs no word patch. The original 24-byte frame and single call relocation remain.

[Verification](../../scripts/verify-attached-actor-strip.py) connects the linked walker, retail registry and callback for all four row combinations and sixteen attachment masks. All 64 cases verified node order, helper arguments, argument home and stack restoration. Native 32-bit tests passed 64 cases each at -O0, -O2 and -O3 and detected three deliberate errors. The strip helper was stubbed. No gameplay or hardware test ran.

The complete 33-function object was unchanged. The private and production links preserved the ELF. The 1,475-object audit found no unexpected changes. Existing Make recipe warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,837 guard rows cover 1,049 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
