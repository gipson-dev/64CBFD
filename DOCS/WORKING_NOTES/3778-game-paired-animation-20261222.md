# Paired animation state timer - 2026-12-22

func_1507E2B0 updates two animation state bytes at 0x6A and 0x6B. The only direct Game JAL is at 0x1507E7A4 in func_1507E73C. Actor type 0x2B and global flag D_800C35EA equal to one bypass the update. A valid selector at 0x127 and a nonzero extension byte at 0x120 force both states to one without touching the timer.

Otherwise each state above two resets to zero. Timer equality subtracts down to zero without toggling. Only a smaller timer expires. Byte 0x6C equal to one suppresses the toggle on expiry. The low bits flip independently, with a one-tick reload unless the first state becomes zero. That path takes the unsigned RNG remainder modulo 140 plus ten.

IDO emits 68 words with a 24-byte frame and five relocations. Ten guarded edits allocate the comparison constant in a2 and the stored constant in a1, moving one materialization before the timer comparison and correcting the two branch displacements. Both constants are one. No path reads the relocated value across the RNG call. This closes the private investigation in Note 3673.

Both raw and padded MIPS passed 4,096 direct cases and 4,096 through the retail caller each, checking the entire actor, stack restoration and RNG count. Caller tests used equal channels, zero duration and an enabled predicate. The RNG was controlled. Cases covered null extension bypass, signed delta extremes and high-bit RNG returns. SDK32 passed 65,536 cases per optimization level at -O0 and -O2. Both caught mutations to the type gate, second toggle and modulus.

The frozen 541-slot inventory has 325 assembly entries covering 255,368 bytes with 190 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,726 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
