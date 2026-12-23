# Endpoint basis setup - 2026-12-22

The two direct Game callers are func_15136F50 and func_151C577C, at 0x15136FCC and 0x151C57E4. Both remain assembly. Each passes five stack-backed vector destinations followed by up to three source pointers. The retail image contains no aligned pointer to func_15137C64.

With two endpoints the routine copies each into its own output. With one it duplicates that endpoint. No endpoints returns 0. Without an explicit direction the routine normalizes the endpoint difference in place with func_15145128, returning 0 on zero length. An explicit direction is copied unchanged. The result is 1 when func_15146078 constructs the two perpendicular axes and 2 when that step fails. The first caller distinguishes status 2 from status 1.

IDO emitted all 107 words, a 48-byte frame and both call bindings directly from C. The full game_161520 object, including the separate effects translation unit, matched without guard changes.

Raw and padded MIPS each passed 1,024 direct cases and 1,024 from each caller entry through the return from this helper. The linked normalization and basis routines ran with the original inline sqrt.s instructions. Checks included missing endpoints, coincident points, explicit zero and non-unit vectors, status values, untouched destinations, axis length and orthogonality. Native SDK32 tests with instrumented helpers passed 65,536 cases per profile at -O0 and -O2. Both rejected changes to endpoint selection, subtraction and status 2. Tests exclude the rest of the callers and rendering.

The frozen 541-slot inventory has 306 assembly entries covering 249,528 bytes with 171 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,745 converted functions matched with zero address drift. Of these, 4,015 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
