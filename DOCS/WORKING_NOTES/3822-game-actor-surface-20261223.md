# Surface effect dispatch dispatch - 2026-12-23

func_151C3B0C selects a palette using D_800BE9F0 and the low five bits of the word at record offset 0x198. The material and effect names are descriptive. The three callers are func_150E411C, func_150EC45C and func_150FC368. Their declarations now use byte masks to match the loads at stack offsets 0x1E7, 0x1EB and 0x1EF. The last caller can exclude one camera from the trail. No aligned function pointer was found in the extracted image.

| D_800BE9F0 | Material | Palette |
| --- | --- | --- |
| 43 or 48 | 1 | 3 |
| 43 or 48 | Other | 4 |
| 4 | 11 | 1 |
| 14 | 1 or 10 | 2 |
| 52 | Any | 3 |
| 39 | Any | 5 |
| Other combinations | Any | 0 |

The fallback clears the sprite, trail and emission chances. The fourth chance remains active. Every path still draws four random fractions for the comparisons. Successful tests consume additional random values in the original order. The trail uses current minus previous position. The emission layout follows generated_105760.c. The final effect truncates the coordinates and uses a separate two-color table.

## Matching and verification

- IDO emits all 536 words and 51 relocation bindings directly. Declaring the copied tables in the blocks where they are used recovered the address scheduling. Setting the first alpha byte before the RGB loads recovered the final register order. The 0x1D0 frame matches and all 93,649 existing guards are unchanged.
- Retail, raw and padded MIPS each passed 9,408 cases with controlled random draws and submission hooks. Seven selector values, all 32 materials and both modes were combined with 16 direct probability patterns and all three caller routines. The camera-aware caller covered a null actor, valid links to each of four cameras and mismatched actor identities. Checks included strict probability boundaries, packet contents, mask routing, call order and stack return.
- Native builds at -O0 and -O2 each passed 65,536 cases across selector values 0 through 63 with sequential integer draws. Both rejected deliberate changes to the palette, final comparison, trail mask and emission color source.
- Production Make rebuilt the owner and three callers. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,771 converted functions matched with no address drift.
- All 541 original slots verified. The 280 remaining assembly entries span 233,256 bytes with 142 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
