# Four actor parts

The single retail call at 0x15138D7C is in func_15138C80 for actor types 0 and 7. Its existing declaration passes the actor, point, surface, byte slot and context. The aligned ROM scan found no pointer reference.

An unsigned draw modulo six selects a mask from 4, 12, 6, 7, 13 and 0. Set bits request attached parts 122 through 125 with lifetime 100. A successful allocation receives tag 12 at offset 0x170. The attachment pass precedes both early exits for a missing transform or a low nibble of 15. Otherwise a point burst precedes the detached parts 118 through 121. A failed allocation leaves its mask bit set, so the corresponding detached part is still skipped.

The compiler emits all 310 words with a 464-byte frame and 35 relocations. The raw object has the same register differences as [the default effect](3893-game-default-actor-parts-20261223.md). Raw s6, s7, s8 and s5 hold the actor, mask address, slot and context that retail keeps in s5, s6, s7 and s8. The checker compared the register fields and the independent saves. Alternative loop forms and local declarations did not remove that rotation. Twenty-eight guards cover it and the save order. Eight bind ROM-checked motion constants at D_800A4978 through D_800A4984. Existing guards stayed unchanged. Corrupting a load or relocation caused the padder to reject the candidate.

The MIPS harness entered the retail dispatcher in 256 cases. With controlled queries, RNG, allocations, transforms and effect helpers it exercised both types, all mask choices, alternating allocation outcomes and both early exits. It checked the exact sequence of attachment and detached part IDs independently of trace comparison. Retail, raw and padded traces agreed across 42,401 words. Native 32-bit -O0 and -O2 builds matched and detected changes to the attachment lifetime and pitch modulus. Visible gameplay remains untested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected bytes stayed identical. Only this routine changed language in progress data. All 5,838 converted functions match without drift. Independent US ROM reproduction matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory accounts for all 541 original slots. The remaining 213 assembly functions occupy 172,856 bytes with 74 frames for review.
