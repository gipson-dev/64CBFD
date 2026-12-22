# Impact heading - 2026-12-22

func_151D42E8 submits an impact at the supplied point. The two JAL sites at 0x151C16F8 and 0x151C1718 in func_151C1654 pass commands 0x24 and 0x25 as the fifth argument. The fourth argument is unused. The source is an actor in the D_800CC2D0 array, indexed with the retail stride of 0x32C.

Without a direction the heading is zero. Otherwise func_150484A0 takes the X and Z components. The result is scaled by D_800AB1D0 (10430.3779296875), truncated, rotated back a quarter turn and marked with bit zero. The host path truncates through u32 first so that a full turn can wrap to a halfword without overflowing a float-to-u16 conversion.

IDO emits all 72 words in order with a 40-byte frame. Independently applying the six compiler relocations reproduces the complete retail function. Two expected-word guards preserve the reference assembler's HI16 and LO16 bindings for D_7FFFC000. That absolute symbol resolves to the conversion mask upper half 0x8000 and signed immediate -0x4000. The padded object has eight bindings and is identical to the previous production object. This function counts as guarded.

The linked dispatcher passed 2,048 MIPS cases with both modes, absent directions, axes, quadrants, the real angle and square-root routines, and a controlled submission endpoint. Native C passed 65,537 cases at each of -O0 and -O2 with undefined behavior and float-cast-overflow sanitizers, using a controlled angle and submission fixture. Separately, 36 midpoint source variants for func_151D3E6C failed to recover the required 42-word size. That function stays in assembly.

The frozen 541-slot inventory has 339 assembly entries covering 264,860 bytes with 200 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,712 converted functions matched with zero address drift. Of these, 4,003 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
