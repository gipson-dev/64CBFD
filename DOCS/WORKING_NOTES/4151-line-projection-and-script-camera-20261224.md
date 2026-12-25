# Line projection and script-controlled camera

The unguarded count advanced to 4,431 of 5,919 (74.86%). The remaining 95,378 guard rows cover 1,488 C functions. At this denominator 9 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1514563C | 65 | 0 | 18 | projectPointOntoLine |
| func_150BE850 | 87 | 17 | 6 | updateScriptControlledCamera |

The projection routine writes the factor directly through its optional output, using a local fallback for null. Removing the separate amount variable restores the original 32-byte frame. A zero direction returns failure without changing either output. The caller func_15145548 clamps the point but leaves the factor unchanged. For overlapping buffers it reads the origin and direction again after projection.

The script camera callback at 0x800896B8 retains the existing 32-bit address ABI used by func_15130230. Storing the height directly at offset 0x374 before the two width stores matches the original schedule. Its 87 compiler words are followed by one zero alignment word. See [Note 2376](2376-game-query-camera-callback-matches-20261113.md) for the script query ABI.

Run python3 -B scripts/verify-line-projection-and-script-camera.py for compiler checks and 96 cases per guest image. Run python3 -B scripts/verify-native-line-projection-and-script-camera.py for the same cases at O0, O2 and O3. The 80 geometry cases include the actual segment wrapper, optional factor, zero direction and four output locations. The 16 camera cases model external calls and check script queries, transition order, dimensions, flag changes and exit handling. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
