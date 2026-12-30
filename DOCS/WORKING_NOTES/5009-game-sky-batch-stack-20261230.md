# Game sky batch stack

[drawSkyTileBatch](../../conker/src/game/generated_13D350.c#L323)
is the sky tile renderer `func_15110CFC` described in
[Note 3564](3564-game-sky-tile-batcher-match-20261220.md).

Declaring the image pointer after the batch slot moves 21 stack accesses
up four bytes. The first index, count, row and column now use the retail
offsets 0xD8, 0xDC, 0xEC and 0xF0. Fourteen words now match directly.
Seven still need register or scheduling adjustments. The 368-byte frame
and all 16 relocations are unchanged. IDO emits 355 of 652 words directly.

## Verification

Tools commit `a5402111` removes the four slot remaps from the independent
schedule. Run `python3 -B -m unittest tools.tests.test_game_sky_batch_15110cfc`
to check the caller at 0x151122E8, the complete schedule, 128 guest cases,
native output at -O0 and -O2 and two negative controls.

The private object and independent link matched the baseline. Production
reproduced all 1,475 object hashes, the ELF, map, binary and progress CSV.
All 5,919 converted functions still match. The reconstructed US ROM is
67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
