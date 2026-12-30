# Game horizontal attachment strip schedule

[drawHorizontalAttachmentStrip](../../conker/src/game/generated_1CA420.c#L400) (func_1519D9F4) now matches 326 of 512 words directly, up from 296. IDO folds an adjacent jump before writing the texture row on the first vertex. The remaining 186 guards use a subset of the previous offsets. All 19 relocation sites are unchanged.

The [strip regression](../../tools/tests/test_game_horizontal_strip_1519d9f4_study.py) now pairs t2 and t3 in retail order at the main loop instead of exchanging them. The two floating-point width registers still exchange roles. The test checks the new raw fingerprint and retains the retail reference, path coverage and all 11 mutation checks.

## Verification

- The symbolic comparison covered 6, 14, 6, 6 and 16 paths from the five entry points. Only word 182 was unvisited in both versions.
- Selector 3 dispatched through the retail caller in 288 guest cases per stream. The native SDK32 check exercised 256 phases across two view directions at -O0, -O2 and -O3 with modeled graphics helpers. It checked vertex position and texture coordinates. Visual rendering was outside this test.
- The other 22 raw functions, padded object and independently linked ELF were unchanged. Production retained all 1,475 object hashes, ELF, map, binary and progress CSV.
- All 5,919 converted functions matched with zero drift. US ROM verification retained all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The PC port uses separately recompiled code.
