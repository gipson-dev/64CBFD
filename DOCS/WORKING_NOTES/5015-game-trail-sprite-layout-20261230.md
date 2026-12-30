# Game trail sprite layout

[updateAttachedTrailFeed](../../conker/src/game/generated_1C2C60.c#L2131)
names `func_15199C34`, the second timer selector 12 at 0x8008A26C.
[Note 3506](3506-game-trail-feed-guarded-match-20261220.md) documents the
original ring update, particle submissions and player events.

[Note 5014](5014-game-trail-feed-stack-20261230.md) restored the burst
render record at sp+392. The sprite packet now also matches retail at
sp+232. The MIPS regression asserts both offsets for both versions and
continues to check the untouched padding with different fill bytes.

The ring update writes elapsed time back to the feed before the burst loop
can reuse the local for speed. The fallback vectors are declared alongside
that local. The sprite flags and zero fields are initialized in retail order.
The event countdown draw remains after the event submission. None of the
random calls changed order.

IDO emits 436 of 860 words directly in the same 688-byte frame, up from
392. The change removed 44 guards without adding new offsets. All 44
relocations and all 30 direct call targets are unchanged. The remaining
424 guards still cover register allocation, scheduling and control flow.

## Owner and verification

All three compiler profiles preserved the other 68 functions and the
literal pool. Only the text and callback hashes changed in the binding
manifest. Tools commit `50b4a0b9` updates the raw bound hash, direct word
count, sprite offset assertion and native mutation for the renamed local.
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
