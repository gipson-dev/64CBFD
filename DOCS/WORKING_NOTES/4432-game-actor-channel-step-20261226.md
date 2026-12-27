# Actor channel step classifier

classifyActorChannelStep (func_1502EE8C) emits all 26 words and both relocations directly. Testing values at or above two first and nesting the four-or-higher case recovers the retail branch directions and delay slots. Six guard rows were removed.

The caller [func_1502EEF4](1210-game-slot-byte-updater-byte-match-20261010.md) uses channels zero and one at actor offsets 0x6A and 0x6B. Values 0 and 2 request a decrement, 1 and 3 request an increment, and higher values request a reset to one. The caller applies the limits and skips channel values at or above ten. Its own guards remain in place.

## Verification

Run `python3 -B scripts/verify-actor-channel-step.py` under WSL. The [verifier](../../scripts/verify-actor-channel-step.py) checks fresh IDO output against the production object and compares the linked classifier and caller chain with retail.

- All 26 instructions ran across 13,312 guest cases covering 26 slots, two channels and 256 byte values. Another 3,840 cases exercised the updater and final flag callback, and 160 checked dispatcher call gates.
- Each native SDK32 profile ran the same exhaustive input set at -O0, -O2 and -O3. Controls changing the threshold, subtraction and channel selection all failed as expected.
- The private 38-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,185 guard rows cover 1,068 Game, 57 Init and one Debugger function.
