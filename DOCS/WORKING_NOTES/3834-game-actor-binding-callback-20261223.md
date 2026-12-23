# Actor binding callback 83 - 2026-12-23

Recovered func_150C44A4, the final assembly routine in generated_F15D0.c. The only aligned reference in the decompressed US image is at 0x22F0F4, slot 83 of D_8008A4E8. Dispatcher func_15149264 passes a struct260 pointer. Constructor func_150C4120 selects callback 0x53 and installs the 28-byte payload at +0x28. Its two floating-point fields are emission timers. The last word stores the sound handle.

The callback expires recycled owners. Missing matrices or state bit 1 suppress the attached effect. The normal path uses a three-segment matrix lookup. The special path uses four descriptor segments and falls back to a point 800 units above the actor if the transform fails. A missing descriptor returns early. The level 2 check gates only the primary timer. The secondary loop adjusts horizontal velocity using the motion provider and submits the ground result to func_151D9014. Host builds sequence each random draw explicitly.

## Verification

- All 397 IDO instructions and the 272-byte frame matched directly. The only compact literal, 0.6f, matches D_800A03CC. The Makefile binds that symbol. All 60 relocations resolved and the entire padded object matched. The guard count remains 93,716.
- Retail, relocated raw and padded guest code each passed 1,920 cases. Half ran through the original dispatcher. The harness intercepted helper calls and checked call order, interpolation, input and output buffers, timers, conditional sound creation, motion adjustment and emission arguments.
- Native 32-bit C passed 1,280 cases at each of -O0 and -O2 using controlled helpers. Four deliberate mutations failed in each profile.
- Targeted production Make rebuilt the owner. All 1,475 objects, ELF, map, binaries and 189,088 protected bytes remained identical. Independent US ROM verification passed 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or PC port test was run.

## Callback table audit

Compared the rebuilt and retail arrays of 104 big-endian pointers starting at decompressed offset 0x22EFA8. Each distinct address resolved to a C progress row and a matching .game ELF symbol. The 104 linked extents matched retail across 75,928 bytes. Of those callbacks, 59 have 3,104 word guard entries in total and 45 have none. The largest guard counts are 361 for func_151D014C, 344 for func_151A11E4 and 314 for func_151A1FB4.

All 541 original slots verified. The 268 remaining assembly entries span 221,412 bytes. The frame screen identifies 130 Game candidates for further ABI and caller review. All 5,783 converted functions match without address drift.
