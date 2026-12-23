# Descending floor contact - 2026-12-22

func_151B5E94 and func_151B6254 call func_15133894 at 0x151B5FB0 and 0x151B62FC. Both forward the result. The only aligned retail pointer to the function is at ROM offset 0x22E3A4 in the dispatch table at 0x800898E4.

The routine saves the previous position before func_151337C0 advances motion. When flag bit zero and the floor callback index are set and Y has decreased, func_15046C80 probes at the new X and Z from old Y plus radius down to new Y minus radius. A successful query suppresses the callback if the surface pointer is present and its byte at +0x4F has masked value 0x40 under mask 0x60. Otherwise D_80089934 dispatches with the old position, height and contact vertices. The signed low byte of the callback result replaces the default return value of one.

IDO emitted all 80 words with an 80-byte frame, two direct calls and a HI16/LO16 table binding. Three guards at +0xB8, +0xC0 and +0xC8 change only the surface pointer register from v0 to a0 across the load, null test and flag load. The private comparison checked the register fields and all other bits. The 93,514 guard rows now cover 1,729 converted functions.

Raw and padded MIPS each passed 2,048 direct cases and 2,048 at each JAL site, executing the motion update with controlled query and callback endpoints. SDK32 native tests with controlled motion passed 65,536 cases each at -O0 and -O2. Both profiles rejected mutations to the surface mask comparison, signed return and strict descent test. These checks cover the call sites and exclude the rest of the callers and live collision engine.

The frozen 541-slot inventory has 313 assembly entries covering 252,064 bytes with 178 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,738 converted functions matched with zero address drift. Of these, 4,009 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
