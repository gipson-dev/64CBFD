# Viewport passes and camera heading blend

The unguarded count advanced to 4,417 of 5,919 (74.62%). The remaining 95,696 guard rows cover 1,502 C functions. At this denominator 23 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15019BB8 | 68 | 15 | 7 | appendViewOverlayPasses |
| func_15122980 | 87 | 11 | 12 | updateCameraHeadingBlend |

The two calls in game_45B80.c consume the returned display-list cursor. Reusing the incoming Gfx pointer and narrowing the view at the call sites yields the original 48-byte frame. The viewport address starts at offset 0x40 and combines a 0x180 view stride with the 0x10 buffer stride. Either view mask enables the optional draw pass before the two selector-4 rows.

The camera routine now uses the struct108 pointer declared by callers in game_14FF90.c and generated_14F580.c. Reading the angle directly removes a temporary and restores the 80-byte frame. One zero alignment word follows the 87 compiler words. Mode 4 bypasses the blend and still calls all three trailing helpers.

Run python3 -B scripts/verify-viewport-and-camera-heading.py for raw compiler checks and 22 cases per image with modeled helper calls. Run python3 -B scripts/verify-native-viewport-and-camera-heading.py for the same cases at O0, O2 and O3. Coverage includes four views, all mask combinations, the open interval from 180 to 270 degrees, disabled blending, the flag override and the mode 4 bypass. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
