# Vertex double buffer - 2026-12-22

func_151D5D60 manages a pair of vertex buffers for each signed view index. It clears the optional creation flag, allocates twice the requested byte size on first use and reports a null output on failure. Existing slots are reused. D_800BE9C0 selects the first half when nonzero and the second half otherwise. The recovered signature matches the existing caller declarations.

The 52 words match with one allocator call and two global address relocations. No guard was added. The linked image contains 55 direct calls from 49 C and six assembly functions. The MIPS harness started at each JAL with prepared inputs, ran its delay instruction and the complete helper, and stopped at the return address. A controlled allocator checked size and policy. Across 3,960 cases the harness checked neighboring slots, output address, stack restoration and the optional flag on success, reuse and failure. The native 32-bit harness ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,649 converted functions matched with zero address drift. Of these, 3,943 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
