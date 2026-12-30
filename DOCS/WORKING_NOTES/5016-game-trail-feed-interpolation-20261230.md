# Game trail feed interpolation

[updateAttachedTrailFeed](../../conker/src/game/generated_1C2C60.c#L2131)
names `func_15199C34`, the second timer selector 12 at 0x8008A26C.
[Note 3506](3506-game-trail-feed-guarded-match-20261220.md) documents the
original ring update, particle submissions and player events.

[Note 5015](5015-game-trail-sprite-layout-20261230.md) restored the
sprite packet at sp+232. This pass keeps both packet offsets and the
688-byte frame. The interpolation threshold and reciprocal now use
1.0f consistently. The inverse precedes the step in the declarations.
The ring wrap compares the limit against the incremented cursor.
Explicit unsigned casts replace the two temporary random values without
moving the event submission relative to the draws.

IDO emits 859 words. After aligning around the duplicate 1.0f upper
immediate at retail word 67 (zero-based), 771 words match directly.
One of the 88 replacement rows also inserts that delay-slot instruction.
The remaining differences include the owner and source register exchange,
cursor reload on the loop back edge, emitter scheduling and byte constants.
All 44 relocations and all 30 direct calls retain their targets.

## Owner and verification

All three compiler profiles preserved the other 68 functions and the
literal pool. Later compact offsets shifted by four bytes, requiring a
binding manifest refresh. Padded and linked addresses stayed fixed.
Tools commit `1ae741a5` derives all 860 retail words from the bound
compiler output independently of the CSV and compares them to retail.
Run the following in the US build environment.

```sh
python3 -B -m unittest tools.tests.test_game_trail_feed_15199c34_study tools.tests.test_game_trail_feed_native_15199c34_study
```

The caller and callback passed 512 paired MIPS cases. Native builds at
-O0, -O2 and -O3 reproduced the pinned fixture and rejected six mutations.
The helper services are simulated. Gameplay was not tested.

The private object and independent ELF matched the baseline. Production
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions match. The 67,108,864-byte US ROM retained
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
