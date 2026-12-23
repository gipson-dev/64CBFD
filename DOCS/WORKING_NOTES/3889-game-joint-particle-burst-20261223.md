# Joint particle burst

The single retail call at 0x151AF59C comes from func_151AF4D0 in generated_1D92F0.c. The caller transforms two points through a joint matrix and supplies their addresses, a randomized speed, a byte channel and a context. The existing declaration agrees with the recovered void function. The aligned pointer scan found no reference.

The routine probes above the first point using its Y coordinate as the threshold. Only a successful query with surface state 3 takes the first path. It emits 10 to 20 particles with velocity proportional to the segment. Other results generate 3 to 7 spray particles followed by 10 to 20 mist particles, each with randomized direction and a contribution from the segment.

The owner now uses IDO's -Wo,-strictIEEE option. This preserves the floating multiply by zero in the first path. The random call that feeds it must still occur. Native builds explicitly sequence the draws to match IDO. The only compact changes in neighboring functions were three shifted constant or table offsets. Their existing guards still bind the same retail destinations.

The compiler generated 394 words, a 328-byte frame and 56 relocations. Fourteen guards bind seven literals checked against the ROM. Twelve more restore three instructions ahead of RNG calls, their empty delay slots and six branch destinations. The padded slot matches all 397 words. Stale word and relocation controls failed as expected.

Private MIPS tests compared retail and the relocated raw candidate in 192 cases starting at the call site and 64 through the full joint-pair caller. The transform, ground probe, RNG, direction and particle helpers were controlled. Cases included a failed query leaving state 3, a successful query with state 3 and a successful query with another state. Native 32-bit -O0 and -O2 builds matched the 192 call-site traces and rejected changes to the state test and lifetime quotient. The native fixture uses the exact retail float at D_800A4608, since rounding it to -0.302f changed the result. Visible gameplay remains untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,833 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 218 remaining assembly functions occupy 180,372 bytes with 79 frames for further review.
