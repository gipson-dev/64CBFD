# Game trail feed stack

[updateAttachedTrailFeed](../../conker/src/game/generated_1C2C60.c#L2131)
names `func_15199C34`, the second timer selector 12 at 0x8008A26C.
[Note 3506](3506-game-trail-feed-guarded-match-20261220.md) documents the
original ring update, particle submissions and player events.

The callback now uses its owner parameter directly and applies D_800A8AE0
to the fallback direction without a separate length variable. The event
duration and intensity have separate unsigned random draws in the same
call order. IDO still emits 860 words in a 688-byte frame. Direct matches
rose from 336 to 392. No new guard offsets were needed.

The render record now starts at sp+392, matching retail. The sprite packet
moved from sp+220 to sp+228 and remains four bytes below retail. The tests
still check the padding bytes separately for both implementations.

## Owner and verification

An earlier trial also changed func_1519B4B8 and was rejected. Spelling out
the actor state comparison against zero preserved all 68 neighboring
functions and the literal pool. The owner manifest records two updated
text hashes and the D_800A8AE0 relocation pair moving from words 72 and 73
to 75 and 76. All 44 relocations are accounted for. The 30 direct calls
retain their targets and order.

Tools commit `fd09af7e` updates the bound hash, direct word count and
descriptor address checks. Run the following in the US build environment.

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
