# View-facing projectile trail - 2026-12-23

func_1513DB00 dispatches through D_80089E1C using the actor byte at 0x73. Slot 20 at 0x80089E6C is the sole aligned pointer to func_151C2AD0. No direct Game calls were found. The callback takes an actor and a signed 16-bit view index and returns the first vertex or NULL.

The four vertices join the actor position to the point obtained by subtracting the smoothed projectile vector. The cross product of the segment and the camera-to-midpoint ray sets the strip width direction. A zero cross product collapses the width without dividing by zero. The actor end uses the actor alpha and the trailing end fades to zero. Both halves of a newly allocated buffer receive the template before any coordinate writes.

## Matching and verification

- IDO produced 222 words with four call relocations and a 176-byte frame. The compiler folded the 0x110 motion base into three float loads. Five guards restore the separate base instruction, address the three loads through it and adjust the null exit by one word. The resulting 223 words and full owner match retail. The manifest has 93,672 guards.
- Retail, raw and padded MIPS each passed 720 controlled cases through the indirect call at 0x1513DC24. Checks covered allocation failure, four views, fresh and reused storage, both halves, axis orientation, collapsed and end-on trails, signed widths, alpha and sentinel bytes.
- Each version passed 600 additional cases with retail buffer selection, memcpy and camera lookup. Only the heap allocator was simulated. Its request was checked for 128 bytes and arguments 1, 2, 1.
- Native 32-bit builds passed 336 cases each at -O0 and -O2. Both rejected mutations to the cross product, alpha offset, endpoint and second template destination.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,775 converted functions matched with no address drift.
- All 541 original slots verified. The 276 remaining assembly entries span 229,676 bytes with 138 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
