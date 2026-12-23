# Attachment trail callback 65 - 2026-12-23

Recovered func_151D4794 in generated_200930.c. The only aligned reference to the callback in the decompressed US image is at 0x22F0AC, slot 65 of D_8008A4E8. The dispatcher func_15149264 passes a struct260 pointer. The constructor func_151D469C installs the 32-byte ActorEffect151D469C payload starting at offset 0x28.

An inactive actor or mismatched identity expires the record. When a matrix is available and the state permits sampling, D_8008FC70 selects an attachment sampler. The prior ready bit determines whether there is a segment to process. The first successful sample only sets up the next update. Distances greater than five skip emission. At exactly five units the callback still advances the accumulator. Each iteration above 1.0 consumes one unit even on allocation failure. Successful requests receive a 16-byte payload at offset 0xA8.

## Verification

- IDO emitted all 297 retail instructions and the 272-byte frame directly. The Makefile binds the single 0.298f constant to D_800AB20C. Its bytes matched the US literal and all 37 relocations resolved correctly. No word guards were added. The padded object matched the original and the guard count remains 93,716.
- Retail, relocated raw and padded code each passed two sets of 2,688 guest cases, including one with distinct random draws for interpolation, offsets, parameter and size. Half used the original dispatcher. The original length routine checked the movement cutoff. The harness intercepted sampler kinds 0 and 6, random draws, allocation and copying. It checked the actor payload, request fields, extra bytes and draw order.
- Native 32-bit C passed 9,216 cases per optimization profile at -O0 and -O2. Four deliberate mutations failed per profile. These tests used controlled samplers and a native length calculation.
- Targeted production Make rebuilt the owner. All 1,475 objects, ELF, map, binaries and 189,088 protected bytes remained identical. Independent US ROM verification passed 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or PC port test was run.
- All 541 original slots verified. The 104 distinct callback-table entries now include 103 C routines and one assembly routine, func_150C44A4 at index 83. The 269 remaining assembly entries span 223,000 bytes. All 5,782 converted functions match without address drift.
