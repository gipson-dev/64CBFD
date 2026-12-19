# Note 3372 - HUD sprite update

Replaced the zero-return placeholder in `game_BC510.c` with a void update for six HUD sprites. The routine advances the shared cooldown, starts one eligible sprite, grows it, updates its rising and oscillating movement and handles expiration. The existing renderer shares the named origin, amplitude, rise speed and angle fields.

## Incoming stack behavior

[Note 3370](3370-game-hud-spawn-stack-20261219.md) identifies the nonzero frame-driver word at SP+0x44. Native C models that path explicitly. The guarded guest build preserves the actual incoming flag when the computed lifetime is positive. It also preserves the unused stack read at SP+0x3C on the disabled path. A zero flag can suppress spawning on a direct guest call.

## Compiler and tests

The earlier 209-word experiment in [Note 3371](3371-game-hud-connected-helpers-20261219.md) selected the flag at compile time. The installed source uses a 212-word IDO build with loop unrolling disabled for this function only. The 118 checked edits include the stack adjustments, saved-register swap, timer and state dispatch, signed growth-loop comparison, wave scheduling and six-record end address. The padded function matches all 836 retail bytes at ROM offset 0xBCEA4. Placing its definition last preserved the neighboring renderer. All other function bytes and relocations in the object were checked.

The intermediate guest stream with only the stack-path changes and the final guarded stream both agreed with retail across 2,048 cases. Inputs included zero, one, 0x800BE9D0 and 0xFFFFFFFF. Comparisons included external stores, helper calls, seed and final memory. Native 32-bit tests covered 2,048 normal frame-driver cases at each of -O0 and -O2. Tools commit `8f7f2b63` verifies the installed slot and mixed sprite states. All seven helper and stack tests passed.

## Production

The mirror and production builds matched the independent ELF prediction `4ee2d1b8e54c4810d8b2f6f072b33bd186e721f3a3cef5436b41457261b93de8`. The target bytes and symbol size changed. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed intact. No visual gameplay test was performed.
