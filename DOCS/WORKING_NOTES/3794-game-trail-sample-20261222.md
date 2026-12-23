# Trail sample interpolation - 2026-12-22

The three direct Game callers are func_150F695C, func_15137E60 and func_151C5E74. Their calls occur at 0x150F69A8, 0x15137EAC and 0x151C5EC0. No aligned function pointer was found in the retail image.

The helper interpolates the two three-component endpoints at the supplied time. It multiplies their difference by the trail value at +0x74 to obtain velocity. A floating random draw sets the angle, unsigned integer draws select lifetime from 30 to 60 and alpha from 100 to 255, and a final floating draw sets scale.

The multiply precedes the base coordinate in each sum. Reading the trail field through the context argument preserves the retail register assignments. Adding negative 456.0f preserves the signed constant and floating add. IDO emitted all 97 words, a 32-byte frame and six relocation bindings directly. The complete game_161520 object matched with its separate effects unit. The guard ledger is unchanged.

Raw and padded MIPS each passed 1,024 direct calls and 1,024 through each of the three caller prologues up to return from the helper. The harness checked the 48-byte output region including the untouched padding byte, stack restoration and random draw order. Native SDK32 tests passed 65,536 cases per profile at -O0 and -O2 and rejected velocity sign, alpha modulus and angle coefficient mutations. The tests used controlled random draws and excluded subsequent particle submission and rendering.

The frozen 541-slot inventory has 307 assembly entries covering 249,956 bytes with 172 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,744 converted functions matched with zero address drift. Of these, 4,014 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
