# Game record mode registry - 2026-12-28

[registerAndPropagateRecordMode](../../conker/src/game/generated_14CE30.c#L20) (func_1511F990) emits all 162 words and 12 relocations directly under IDO -O2 -g3. This retires the 64 guards from [Note 4613](4613-game-record-mode-loop-20261227.md).

Masking bits 16 through 23 before the signed category cast restores the first temporary register sequence. Reading and clearing the peer mode through the registry removes the second rotation. Both low-bit clears now use ~3. The byte stores preserve the sharing flag and all higher bits. IDO still reloads the pointer and loop bound after the potentially aliasing store.

## Verification

- [The verifier](../../scripts/verify-record-mode-registry.py) requires exact raw and fitted code and relocations, zero guards, the reset neighbor, linked US bytes and the three direct calls from [Note 4612](4612-game-record-mode-branches-20261227.md).
- The original and relocated compiler streams passed 2,873 guest cases with all 162 words covered, including 24 overlap cases.
- SDK32 passed 2,849 defined inputs through both routes at -O0, -O2, -O3 and LTO. All six negative controls changed the transcript. The archived shared-bit control looks for 0xFC. A private copy changed the final record mask from ~3 to ~7 for that control. The archived tests and their manifest remain unchanged. No gameplay or hardware test ran.
- The independently predicted object and ELF were identical to production. All 1,475 object hashes, 20,292 ELF symbols, map, binary and progress CSV stayed unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the inventory retained 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
