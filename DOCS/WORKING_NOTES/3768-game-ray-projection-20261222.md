# Ray projection - 2026-12-22

func_151D5174 projects a ray onto the plane through the alternate point or the original point when the alternate is absent. The two cross products run in the order cross(cross(axis, second), third). The ray direction and start are at extension offsets 0x130 and 0x13C. The helper requires a matrix palette, an extension and either mode 2 at 0x198 or a nonzero flag at 0x84. Failure clears both output pointers without writing the vectors.

The direct JAL scan found three callers. func_150FF2D4 calls at 0x150FF458, the retained assembly func_151C62D0 calls at 0x151C6654 and func_151D57F8 calls at 0x151D5890. The assembly caller passes the alternate point from stack offset 0x13C. The pending-action caller passes null.

Using a typed view of the extension lets IDO emit the full floating-point calculation in retail order. The 88-byte frame and both JAL relocations match. IDO produces 111 words. Five expected-word guards preserve three failure destinations and schedule the last pointer store before the success branch. The additional return-address reload in the branch delay slot brings the padded routine to 112 words.

Raw and padded MIPS each passed 2,304 cases using the linked cross product. These included 768 rejected projections, 506 finite direct projections, 262 zero-denominator cases and 256 cases through each of the three call sites. The assembly caller test entered at its argument setup. The pending-action test supplied a controlled attachment frame and stopped at the return from projection. The linked MIPS behavior for zero denominators publishes both pointers with non-finite intersection coordinates. The source preserves the unguarded division. A host port should verify its floating-point settings before relying on that behavior.

SDK32 C passed 65,536 cases at each of -O0 and -O2 with undefined behavior checks and five negative controls per profile. Native checks used finite denominators. The MIPS tests cover the parallel case.

The frozen 541-slot inventory has 335 assembly entries covering 262,996 bytes with 196 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,716 converted functions matched with zero address drift. Of these, 4,003 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
