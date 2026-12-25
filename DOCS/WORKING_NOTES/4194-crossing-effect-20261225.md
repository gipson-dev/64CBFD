# Crossing effect constructor

The unguarded count advanced to 4,534 of 5,919 (76.60%). The remaining 94,226 guard rows cover 1,385 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_150E5FD0 | 152 | 7 | 8 | createCrossingEffect |

This supersedes the eight opening register guards in [Note 3029](3029-game-crossing-effect-constructor-match-20261214.md). Initializing lifetime before blue, subtype before opacity and height before width recovers the register order without changing the 240-byte frame, request layout or retained bytes. The only aligned direct call is at ROM offset 0x11421C in func_150E6B84. Its full 172-word slot matches retail.

scripts/verify-crossing-effect.py compares retail, raw IDO and padded code on 1,375 guest cases and 374 access cuts. The 42-word caller window supplies all eleven arguments in 256 cases. scripts/verify-native-crossing-effect.py runs the installed createCrossingEffect through both direct and table calls on 356 SDK32 vectors at -O0, -O2 with LTO and -O3 with LTO. All 24 mutations were detected. Collision and the base factory use bounded models. The caller window does not cover the full emitter and these tests do not exercise live gameplay.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
