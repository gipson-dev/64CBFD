# 3032. Animation effect dispatch for command 0x4E

2026-12-14 · Game · `func_1506DE84` · `conker/src/game_981E0.c`

## Recovery

The animation walker `func_1506AD30` stores each event's payload in `D_800D1580` and calls `D_800863FC[command]()`. Slot 78 at VA `0x80086534` (US ROM `0x22AFF4`) points to this function. Its callback type is `void (void)`. The old zero-return placeholder had no effect.

The 154-word slot spans US ROM `[0x9B334, 0x9B59C)`. The unsigned bounds check rejects payloads outside 0 through 13. The signed low half of the switch address resolves to `0x80099D54` (US ROM `0x23E814`). The next three words hold 0.1f, 0.03f and 0.02f.

| Payload | Observable behavior |
| --- | --- |
| 0 | Submit the actor position when `unk28` compares equal to zero. Read the scale once and pass it twice. |
| 1 | Sample the low byte of the random word. Below 64, reload the actor, submit the effect, then set the payload to `0x106` before calling `func_1506BA4C(300, 1800)`. |
| 2–4 | Pass the current player to `func_1516F1C0`. Cases 3 and 4 have distinct targets with identical arguments. |
| 5–7, 12 | Pass the player and one of four parameter sets to `func_1516F2F8`. |
| 8, 11 | Call the existing actor effect routines `func_1506E0EC` and `func_1506E2CC`. |
| 9, 10, 13 | Call `func_150AFE64` with 0 or 1, or call `func_150AFDB0`. |

## Evidence

- The first private build matched 150 words. A local scale in case 0 produced all **154 direct words**, including the 40-byte frame, with zero new guards, added words or omissions. The 544 prior owner guards and all 327 other functions remained fixed.
- IDO emitted all 14 correct relative case offsets. The target-specific `RETAIL_RODATA_SYMBOL` uses the existing table. The final object has no duplicate pool. All 46 instruction relocations agree with separately assembled original instructions. Inserting those instructions into the frozen baseline produced the identical whole object. Fifteen GNU links exercised five carry layouts, including all 70 table targets.
- The guest runs covered all 154 words, 730 cases including 365 through the complete original walker, and 236 memory-access cut points. Across original, raw and padded code that gives 2,190 complete executions and 708 interrupted executions. Cases include both signs of zero, out-of-range selectors, all random low bytes, changed actor pointers and overwritten payloads.
- The SDK32 driver exercised 720 vectors, including 355 through the C walker, at O0, O2 with LTO and O3 with LTO. All 2,160 runs passed and all 18 mutations were caught. An initial O3 fixture failed on an unaligned SSE stack store. Aligning the freestanding test entry fixed that failure without changing the recovered C.
- Callback tests bound the external effects. The original `func_151875E0` consumes the first two floats in F12/F14, Z in A2, the fourth argument in A3 and four stack arguments. Its separate placeholder remains open. The sampled PC-port scene also contains an empty handler. Active host provenance, gameplay and hardware behavior remain unverified.
- The embedded tools and isolated sibling overlay each ran seven fresh tests, including two IDO compilations. Both shared project checks passed. Existing broad suites were reused with fingerprint checks. The independent image prediction, original-instruction substitution link, private Make and production Make agreed byte for byte.
- One ordinary production IDO invocation rebuilt this owner. The existing Makefile timestamp was retained because the new symbol applies only to this target and the edited source forces it to rebuild. The other 1,454 objects, 5,947 named functions, all conversion rows and 189,088 protected bytes across 720 owners were fixed. The image changed by 479 bytes, comprising 477 code and 2 metadata bytes. No image ranges were excluded.

## Checkpoint

The local evidence directory is `conker/build/game-next-function-1506de84-n392-private`. Replay with the private inputs uses `tools.tests.test_game_animation_effect_dispatch_1506de84_match` and a fresh `CBFD_ANIMATION_EFFECT_DISPATCH_1506DE84_OUT` under the consumer's build directory.

- Production ELF SHA-256 `de6c2e0f14d58f6fcfb9610cfd65503c63375cd5f89fdbe48ea4412f23d01449`
- Read-back private bank SHA-256 `069ac482dd255bf75271fc63785b917dcece58095c15d736293df4b351d6ff3d`

Total **4,992 / 5,527 (90.32%)**. Game **4,319 / 4,854 (88.98%)**. Init 492/492 and Debugger 181/181. Zero drift and 535 still different. The next candidate is `func_1510C8A8` in `generated_138520.c`. Verify its caller and 154-word slot from a fresh baseline. At the current denominator, 259 additional matches reach 95%.
