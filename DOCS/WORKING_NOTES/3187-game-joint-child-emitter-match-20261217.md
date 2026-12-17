# 3187. Game joint child emitter match

2026-12-17 · N553 · `func_151B0B88` · `conker/src/game/generated_1DD500.c`

## Callback and state

The effect dispatcher `func_15149264` calls this routine through `D_8008A4E8[19]` at VA `0x8008A534`, ROM `0x22EFF4`. Its JALR at `0x151492B0` passes the effect record and ignores the result. The table, dispatcher and creator `func_151B09BC` match retail. The callback has no direct JAL callers.

The state at record + 0x28 tracks eleven joints. A dead owner or changed identity sets the record lifetime to -1. If transforms are unavailable or the low nibble is 15, an active group goes through `func_151B1918`. Otherwise the callback updates attached children. A negative timer releases the child with horizontal velocity from the position delta and zero vertical velocity.

Available slots form a ring for randomized selection. A failed creation consumes one pending emission but skips the timer draw, unlink and active count increment. A successful creation copies 40 payload bytes. The initial 12 motion bytes and two trailing bytes retain stack contents. The guest fixture seeds these bytes. Native checks cover defined fields.

## Matching evidence

- The IDO output contains 384 words, a 312-byte frame and 43 relocations. The final 385-word slot at ROM `0x1DE038` matches retail. Of the raw words, 329 stay in place. The ledger guards 55 offsets, including six relocation changes, and adds one branch delay NOP. Each raw instruction has one origin in the transformation. No instructions are omitted.
- Changes cover register assignment, scheduling, equivalent addressing, commutative operand order and branch layout. Both padders agree across five rebase placements. Stale word and relocation controls rejected changes at all 55 guarded offsets. Explicit symbols for the four literals starting at `D_800AA2E0` preserve the 28-byte pool at `D_800AA300`. All 15 neighboring functions are unchanged.
- Each guest stream ran 1,596 cases. Coverage reached 379 of 384 raw words and 380 of 385 retail words. Only the five division traps were unvisited. All 24 instruction mutations were detected. Another 384 dispatcher cases and 768 connected RNG and memcpy cases ran per stream. Transform, release and creation internals use controlled contracts in these tests.
- A rejected draft cleared vertical velocity before writing horizontal velocity. Restoring the retail store order fixed the observable interruption difference. Across 717 injected access faults the revised raw code preserves public memory, calls and observations. At six cuts the raw floating-point status was 0x1004 versus retail 0x0004. The linked build matched status at all 717 cuts. No raw fault PC or temporary register equivalence is claimed.
- The SDK32 native harness passed 252 cases per optimization level at `-O0`, `-O2` and `-O3`. Ten source mutations were detected. The isolated and installed regression suites passed 438 tests each. The shared audit fingerprinted 11,467 unchanged helpers and fixtures.
- The independent link, predicted ELF, isolated Make and ordinary production build agree across the entire file. The 1218 changed bytes comprise 1154 code bytes and 64 symbol and string table bytes. All 1,454 other objects remained identical. There was no ELF growth or address drift.
- The sampled host output still contains a stub. Active host build provenance remains unverified. No port files, Release build or saves changed. Gameplay and hardware behavior remain untested.

Production ELF SHA-256 `3e56484186a07c2aef834fae12685b7f8ace2f2230281ecb137b4f56fb41a1f0`

Private verification archive SHA-256 `64985c4be67387bb0200a68fc581ae78efb53fb8d149ec8c3238421dead9563c`

## Progress

Total **5,151 / 5,527 (93.20%)** and Game **4,478 / 4,854 (92.25%)**. Init and Debugger remain complete. All 376 differences are in Game. Another 100 matches reach the 5,251 threshold for 95%.

The remaining mismatch in this file is `func_151B118C`, motion callback `D_80089CB8[16]`. Its four direct callees match. Resume from [Note 2532](2532-game-motion-impact-callback-semantic-screen-20261118.md) and verify its removal result before adoption.
