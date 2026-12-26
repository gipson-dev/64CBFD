# View projection initialization directly from C

`func_1501A220` (`initializeViewProjections`) takes a signed view count and projection mode. The call at 0x15007D98 in `game_34F20.c` passes D_800BE9E8 and mode 1. Reading D_80082FA0 directly for slot allocation, the loop limit, layout and final extra view recovers the retail register lifetimes. The loop reloads the count after each callback. The existing IDO -O2 -g3 profile emits all 95 words and 26 relocations with a 40-byte frame. All eight guards were removed.

Run `python3 -B scripts/verify-game-view-init.py`. A fresh compiler object matches the production slot. Independently bound code and the caller instruction agree with the ELF and US reference. The 40 MIPS cases check allocation, height rounding, callback order, shared count changes and flags. The SDK32 driver passed 3,010 cases each at -O0, -O2 and -O3. A stale loop bound and an incorrect allocation stride both failed at every level. Callbacks are modeled. No gameplay was tested.

Ten neighbors retained their raw bytes and relocations. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match with zero drift. The inventory retained 132 assembly slots. Independent US ROM verification matched 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

There are 92,137 rows across 1,227 guarded functions, including 1,166 Game, 59 Init and two Debugger routines.
