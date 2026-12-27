# Actor distance tier selection

[Earlier recovery](1215-game-actor-distance-tier-updater-byte-match-20261010.md) established the threshold and callback behavior. updateActorDistanceTier (func_1502C6E8) now reuses a coordinate delta for the three squares and loads the chosen animation into a named local before the callback. IDO emits all 163 words and 14 relocations directly with the original 80-byte frame. This removes 163 guards including 130 unchanged dependencies.

The selector and thresholds are captured before the identity query. Coordinates are read after it. The animation callback runs before the final tier store. The separate two-channel updater func_1502EEF4 retains its guards.

## Verification

Run `python3 -B scripts/verify-actor-distance-tier.py` and `python3 -B scripts/verify-actor-render-dispatch.py` under WSL.

- The [verifier](../../scripts/verify-actor-distance-tier.py) checked fresh IDO output against production and retail. Across 2,303 guest cases, 161 instructions ran. Indices 141 and 144 remain unreachable. Another 100 cases exercised the helper and callback mutations, 120 checked argument forwarding and 430 fault prefixes agreed. Floating-point exception flags and NaN payloads remain outside coverage.
- Each of -O0, -O2 and -O3 passed 1,437,800 native cases. Changing the selector cap or speed boundary failed as expected. The dispatcher suite also passed, including 60 connected cases and 112 parent cases.
- The private 38-function object and independently linked ELF matched byte for byte. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 89,022 guard rows cover 1,067 Game, 57 Init and one Debugger function.
