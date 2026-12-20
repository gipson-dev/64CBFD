# Alternate actor update

The 25-slot pass in `game_77AD0.c` checks the state word of each actor, evaluates the height and activity gates, selects player input, snapshots coordinates and dispatches callbacks. It rechecks the state after callbacks before updating attachments. The speed calculation reads back the float just stored at 0x800D1550. The final player loop uses one-based record IDs to set flags and player bits and maintains the five-tick indicator. The byte at 0x800D35DC is the one-based active index. Writes leave the other bytes intact.

Both direct callers match the US image throughout their bodies. Calls are at 0x15018E54 and 0x150237C0. The declaration in `game_45B80.c` now agrees with the existing void declaration in `generated_49D30.c` and the compiled frame driver is unchanged.

## Schedule and verification

The raw 425-word IDO body has a 120-byte frame and 115 words matching at the same offsets. The guard ledger checks 140 offsets and removes one spill. The retail 112-byte frame places the six-byte fallback input at the same address relative to entry sp. The schedule derives the post-call address again, folds the actor class address into the load and store, adjusts branches and reallocates temporaries. The model derives all 424 words without the guard ledger or ROM.

Run `python3 -B -m unittest tools.tests.test_game_actor_pass_1504a730` with the US inputs, IDO, Unicorn and 32-bit host compiler. All 256 guest cases agreed on callback events and memory, reaching all 15 targets. Native -O0 and -O2 each matched 111,616 bytes of state. All six mutations were detected at -O2. Helper stand-ins cover timing changes, movement and removal during dispatch. Gameplay and the separate PC recompilation remain untested.

The prediction, isolated Make and production ELF match SHA-256 `77ddf770fd4ccc7e4b852cc7298a4958057dd59097ff2c202290ab4fbef82605`. The 57 owner neighbors, 5,925 other linked functions, 1,454 other objects and 189,088 protected bytes are unchanged. No symbol moves were required.
