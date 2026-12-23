# Impact audio dispatch - 2026-12-23

The two direct calls at 151C5150 in func_151C4B0C and 151D4F70 in func_151D4DAC pass an actor, position, direction, type and distance. The latter fixes the type at 9 and substitutes zero distance for a missing hit record. No aligned function pointer was found in the extracted image.

A null actor returns immediately. With D_800BE616 set or no camera, modes 19, 36, 77, 133 and 147 allow a listener query at the truncated position. The unsigned volume must exceed 4096 before shifting right by seven. With a dedicated camera, only modes 19 and 36 allow the direction-based calculation. The distance-adjusted level must exceed 16. The camera angle is converted to a 256-step turn before the pan call. Both paths combine the low five type bits plus one with the level and pan in audio command 8.

## Matching and verification

- IDO emits all 147 words and 16 relocation bindings directly. Keeping the camera pointer, packed command and floating-point level in separate locals placed the level spill at 0x34 in the original 80-byte frame. The guard manifest remains unchanged at 93,649 rows.
- Retail, raw and padded MIPS each passed 5,760 cases. The harness executed the first caller's argument setup and the second caller's type-9 path with and without hit data. It ran the retail type helper and controlled the listener, pan and command calls. Checks covered signed coordinate truncation, the two thresholds, camera angles, packed words and stack return.
- Native builds at -O0 and -O2 each passed 204,800 cases across 256 modes, five actor and camera configurations, five threshold samples and all 32 low type values. Both rejected changes to the two volume comparisons, mode list and direction axis.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,772 converted functions matched with no address drift.
- All 541 original slots verified. The 279 remaining assembly entries span 232,668 bytes with 141 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
