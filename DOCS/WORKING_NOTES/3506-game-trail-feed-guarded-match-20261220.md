# Trail feed and paired emitters - 2026-12-20

The second actor timer selector 12 at 0x8008A26C now uses the recovered `func_15199C34` in generated_1C2C60.c. It validates the source, updates the trail ring and emits burst, sprite and player event requests. See [3505](3505-game-trail-feed-study-20261220.md) for the initial reconstruction and [3504](3504-game-trail-update-guarded-match-20261220.md) for the following action.

## Code and image checks

IDO produces 860 words with the original 688-byte frame. 336 bound words match directly. The 524 expected-word guards account for stack layout, registers, constant loads, scheduling and branch delays. Eight of 44 relocations move. The fallback and integration calls move by one and two words respectively. All 30 direct targets retain their order. The owner check preserves the code and relative relocations of 68 neighbors.

After normalizing the saved registers, the static non-stack memory instruction counts differ by one copy of the cursor load. In the raw candidate word 185 loads the cursor on entry and word 290 reloads it in a taken-only branch delay slot before resuming at word 186. Retail instead reloads the cursor at word 188 on each iteration.

The predicted image, Make mirror and production ELF agree at SHA-256 `4074a15b8267495a7db255b486e56cef374f3fe17fd2ebb1c1dcf45a495f9ccf`. The audit preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. Production reached 5,422 / 5,512 overall and 4,749 / 4,839 in Game.

## Packet boundaries and regression tests

The burst allocator copies 32 motion bytes and a 32-byte render record. The last two render bytes remain unwritten. The sprite allocator copies 112 bytes. Its writer leaves offsets 28, 92?95 and 102?111 untouched. The MIPS tests check these bytes against distinct stack patterns. The raw render and sprite buffers start at sp+384 and sp+220, compared with retail sp+392 and sp+232. The guarded build restores the retail locations. Native comparisons cover only the initialized fields. Any host consumer that uses the remaining bytes needs separate review.

Run the following tests in order with `python -B -m unittest` from the root.

1. `tools.tests.test_game_trail_feed_15199c34_study.TrailFeedStudy.test_owner` under WSL.
2. `tools.tests.test_game_trail_feed_15199c34_study.TrailFeedStudy.test_z_dispatch` with Unicorn.
3. `tools.tests.test_game_trail_feed_native_15199c34_study.FeedNativeStudy.test_native` under WSL.

The 512 paired MIPS runs generated a pinned 1,504,715-byte fixture stream. Native 32-bit GCC passed at -O0, -O2 and -O3 and rejected six mutations. The native movement stub mirrors the Python stub's rounding on writeback. Helper services remain simulated. The host port was unchanged. Gameplay and hardware behavior remain unverified.
