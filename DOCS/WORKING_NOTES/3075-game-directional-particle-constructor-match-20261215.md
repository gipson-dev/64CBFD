# 3075. Directional particle constructor

December 15, 2026

[`func_151C5F44`](../../conker/src/game/generated_1F2730.c) now produces all 151 retail words directly from C. The constructor fills a particle descriptor, submits it to `func_15130280` and returns the result. A null result skips both extra copies.

## Interface and payload

- The assembly caller `func_15139768` passes `0x3F736BE3` in a3 at the call at `0x15139A90`. The callee moves it to f12 and saves it as a single-precision value. [The C caller](../../conker/src/game/generated_17CAF0.c) now uses a float for that field and the same eleven-argument prototype as the definition. Both callers ignore the returned pointer.
- The call at `0x15154840` narrows the channel with `(u8)arg1`. Keeping the old explicit mask with the corrected parameter widths added an instruction to the raw caller. The cast preserves all 128 raw caller words, their relocations, the 40 other functions and the complete padded caller object.
- Two random low bits independently select flags 0x40 and 0x80. Duration −1 clears the lifetime flag and sets the lifetime to 300. The opacity byte selects 29 or 10. The descriptor copies both three-component inputs and initializes velocity to zero.
- On success the function copies the float to offset 0xA8 and an eight-byte record to 0xB0. Bytes 2 and 3 of this record keep their prior stack contents. The guest test checks both seed patterns. The native test checks only defined fields within this record.

## Verification

- The 604-byte slot starts at ROM offset 0x1F33F4. IDO emitted the original 0xB0-byte frame and seven relocations. Both padding methods and separately assembled retail code agree. Fifteen GNU links at five placements checked symbol binding across the low-half carry boundary. There are no new word guards, insertions or omissions.
- The [constructor tests](../../tools/tests/test_game_directional_particle.py) exercised all 151 words across 128 seeded MIPS cases, including both signed duration endpoints and an altered default lifetime as a negative control. Another 64 native32 cases ran the actual factory and constructor together. The tests control random draws and submission results. They do not establish runtime visuals or hardware acceptance.
- All 42 focused tests passed in the isolated and installed trees. Both shared tool checks passed. 11,345 previously recorded helpers and fixtures were fingerprinted. The new test covers the corrected live interface separately from the historical factory snapshot.
- Private and production Make each compiled the two affected units. Only the constructor object changed. Its seven neighbors, all 1,454 other objects, 5,947 other named functions, 189,088 protected data bytes, conversion rows and the full guard ledger stayed fixed. The substitution link and whole-image prediction agree with both builds. The 455 changed bytes comprise 453 code bytes and 2 symbol-size bytes, without growth, symbol reordering or exclusions. Seven negative image controls were rejected.
- The sampled PC-port output contains empty stubs for the constructor, both callers, the random source and submission helper. It contains no matching generated definition of memcpy. Active host build provenance remains unverified. No host, Release or save changes.

ELF SHA-256 `c4e62a49407c8ff6e03d6a779d130fd193af129bbe8f25108d7f1288d9669934`. Qualification archive SHA-256 `b564a1ac8a4740025e11c1a926aba6632df1f5301a41081cda574be98949c888` under `conker/build/game-next-function-151c5f44-n436-private`.

## Progress

Total 5,037 / 5,527 (91.13%). Game 4,364 / 4,854 (89.91%). Init 492 / 492 and Debugger 181 / 181. Zero address drift. Another 214 matches reach 5,251.

Next inspect `func_1514BF9C` in `generated_176A00.c`. Both callers match. The 175-word slot has 171 differences.
