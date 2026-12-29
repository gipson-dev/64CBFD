# Game ground rebound

[updateGroundReboundEffect](../../conker/src/game_161520.c#L1710) (func_151389A8) now emits 132 of 134 words and all eight relocations directly. Using the float mode as the ternary condition lets IDO defer the zero load and recover the scale calculation registers. Both signed zeros select kind zero. Nonzero values including NaNs select kind one when the emission path runs. Mode two skips emission.

The only guards left swap independent instructions at +0x1B8 and +0x1BC. Retail masks the byte argument before clearing f2. The frame remains 96 bytes.

## Verification

Run `python3 -B scripts/verify-ground-rebound.py` under WSL after building US with tools revision b26ad7eb. The verifier uses the live ELF for symbol resolution. Historical replays still default to their original ELF. Registry entry eight at table 0x80089934 points to the callback. The 15 entries and both indirect callers func_15132DDC and func_15133894 matched retail.

There were 582 cases per guest stream and per native profile (O0, O2, O3). The guest tests covered 131 words, excluding words 70, 117 and 121. The checks include signed zero, NaNs, threshold edges, provider mutations and all eleven emitter arguments. Six native mutations were detected. Helpers were modeled and gameplay was not tested.

The independent 65-function object and linked ELF matched the baseline. Production Make preserved the plan, all 1,475 object hashes, ELF, map, extracted binary and progress. The assembly inventory passed. All 5,919 converted functions match with zero drift. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The Debugger float regression passed 6,144 cases per stream and rejected both partial guard removals.

## Scatter follow-up

Private tests of func_151B03B8 reduced the 408-byte frame to 392 bytes by changing random sample lifetimes. Retail uses 376 bytes and saves four floating-point register pairs. The tested 392-byte versions still save six. Disabling constant hoisting produced a smaller 368-byte frame but displaced the argument addresses and call schedule. Keep the existing 190 guards and explicit random draw order until a closer candidate passes the [scatter checks](3911-game-wide-impact-scatter-20261223.md).
