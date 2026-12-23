# Actor part effects

The two direct calls in func_15138C80 pass the actor, point, extra-part flag, ground record, slot and context. Type 3 selects the extra part at 0x15138D9C. Types 5 and 6 omit it at 0x15138DC0. The aligned ROM scan found no pointer reference. The caller declaration now uses byte arguments for the flag and slot, consistent with the callee loads.

An unsigned random draw selects one of six masks in D_800A4160. The four set-bit tests use attachment IDs 89 through 92. Successful allocations receive a one-byte tag of 12 at offset 0x170. These attachments precede both the transform check and the low-nibble exclusion. For a usable transform, the routine emits the point effect and uses the complementary bits to launch parts 78 through 81. The extra part uses ID 72, a distinct offset and different pitch, speed, spin and lifetime ranges.

The existing strict IEEE profile produces all 440 words, a 552-byte frame and 61 relocations. Distinct spellings of unity keep IDO from pooling the scale loads. Native builds sequence the two angle draws before speed. Eight guards bind four ROM-checked spin literals at D_800A48C8, D_800A48CC, D_800A48E8 and D_800A48EC. The existing expected compact load in func_1513A5E0 shifts by 16 bytes. No instruction scheduling guards were added. Stale word and relocation tests rejected both corruptions.

The 256-case MIPS harness ran the retail dispatcher and compared retail, relocated raw and padded versions of the callee. Controlled helpers supplied the actor type, valid point, ground, RNG, allocations, transforms and emissions. Cases included allocation failure, missing transforms and low-nibble exclusion. The first RNG sequence reached just two masks. The replacement sequence explicitly checks all six mask choices for each of the three types with valid transforms. All 46,136 trace words agreed. Native 32-bit -O0 and -O2 matched the corrected traces and rejected inverted extra-part selection and a changed extra ID. Visible gameplay remains untested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected bytes stayed identical. Only this function changed language in progress data. All 5,835 converted functions match with zero drift. Independent US ROM reproduction matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The audit accounts for all 541 original slots. The 216 remaining assembly functions occupy 176,884 bytes with 77 frames for review.
