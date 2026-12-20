# HUD piece update

The restored routine in `game_BC510.c` updates fragment positions and rotation, unlinks expired nodes and tags them through `func_100043B4`. This allocator helper writes the preceding block header, leaving the next pointer readable. A count change starts a 240-tick timer. The HUD moves between -1500 and -600, updates the displayed count on arrival and applies spring motion on axes 0 and 2. Piece zero and pieces one through five use separate growth constants, both 0.03 in the US image.

## Compiler and verification

IDO emitted 442 words and a 72-byte frame. All seven call positions and 296 words match directly. The 146 guarded changes cover floating-point registers, delay slots and scale address scheduling. The independent model in `tools/tests/game_hud_pieces_1508f0d4_schedule.py` derives all 442 words without reading the ROM or ledger. The second compiler profile for `func_1508F9F4` remains unchanged. The only direct caller is `func_1508F0A4` at 0x1508F0AC. Its full 48-byte body matches retail.

Run `python3 -B -m unittest tools.tests.test_game_hud_pieces_1508f0d4` with the local US inputs, IDO, Unicorn and 32-bit compiler. All 512 guest cases agreed on helper events, fragment state and links, counts, motion, timers and scales. Native -O0 and -O2 each matched the 132,496-byte reference trace. Six negative controls were detected. The fully visible cases start with synchronized displayed and requested counts. Helper stand-ins model count and scale changes, block tagging and sound calls. Live rendering, audio and the separate host recompilation remain untested.

The predicted image, isolated Make and production ELF agree at SHA-256 `679f7b2d6fe8ed35477a20eb36eceab737281e56ba3039b6ea5d93a52aa29186`. All 17 owner neighbors, 5,925 other linked functions, 1,454 other objects and 189,088 protected bytes were preserved. The full-image comparison accounted for 11 symbol metadata moves.
