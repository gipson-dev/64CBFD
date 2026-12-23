# Projectile creation and initial update - 2026-12-23

func_151C229C has 27 arguments and 11 direct callers. The retail image contains no aligned literal pointer to the routine. The existing declarations establish the argument order. The owner travels as a 32-bit address. The function returns the new projectile or NULL.

The constructor normalizes either the endpoint normal or the origin axis unless the caller supplied a unit normal or a prepared trace. Collision queries use the matching point and direction. The trace fills a 100-byte region at offset 0x28 of the 176-byte setup record. The direction at offset 0x60 determines velocity and the smoothing target. A successful allocation receives the record at offset 0x110.

Smoothing takes whole ticks. Collision, movement and expiration take the original fractional time. Even a blocking hit still runs the movement and timer calls. A hit, expiration or both release the projectile exactly once.

## Matching and verification

- IDO emits all 294 words and 14 relocation bindings directly with the original 416-byte frame. Assigning the collision result directly to the setup record and reading back its owner for the identity byte recovered the last register lifetimes. The 93,649 existing guards are unchanged.
- Retail, raw and padded MIPS each passed 6,776 cases through the 11 call instructions with controlled argument registers, stack arguments and real delay slots. The harness ran retail memcpy, checked the copied record and adjacent sentinels, and simulated helper outcomes including normalization, trace and allocation failures. It excluded collision with neither an axis nor an endpoint normal because retail supplies no initialized query direction in that combination.
- Each version passed 90 additional integrated cases using a prepared trace and the retail trace, smoothing, collision, movement, timer and copy routines. Random selection, allocation and release were controlled. Position, remaining time, return and expiration were checked across five distances, three time scales and six tick values.
- Native builds at -O0 and -O2 each passed 86,016 cases. Both rejected changes to the chance comparison, velocity axis, discard condition and owner ID offset.
- Production Make rebuilt the owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,773 converted functions matched with no address drift.
- All 541 original slots verified. The 278 remaining assembly entries span 231,492 bytes with 140 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
