# Corner and ring markers from C

[createCornerAndRingMarkers](../../conker/src/game/generated_1F4650.c#L1342) (func_151CA6A0) now matches directly. The two calls from func_151C9BA0 and the descriptor layout documented in [Note 3947](3947-game-corner-ring-20261223.md) remain unchanged.

A local for display mode 1 lets IDO load the comparison value before setting up the ring. The descriptor offsets now precede the dimensions in source order. These writes target distinct fields before the first ring allocation. Four reserved bytes alongside the new local preserve the 248-byte frame. All 16 guards at +0x30C through +0x348 are gone.

## Verification

Run `python3 -B scripts/verify-151ca6a0-markers.py` from the repository root. It compiles the owner without padding, binds all 22 relocations and compares all 267 words with the US image. The private Note 3947 fixture now requires full raw equality for this run. The native extraction skips the intervening color routine. The tests passed 1,920 guest cases including both caller paths and allocation failures, 131,072 native entries and 16 negative controls across -O0 and -O2. Allocation and copy services are modeled. No gameplay test was performed.

The 46-function owner object, all 1,475 production object hashes, ELF, map, binary and progress CSV matched the previous build. Existing duplicate Make recipe warnings remain. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched byte for byte with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,044 remaining guard rows cover 1,020 Game, 57 Init and one Debugger function.
