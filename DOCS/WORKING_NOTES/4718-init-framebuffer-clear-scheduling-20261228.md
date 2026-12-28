# Init framebuffer clear scheduling - 2026-12-28

[clearBothFramebuffers](../../conker/src/init_39C0.c#L28) (func_10003ACC) fills both video buffers with an opaque RGBA5551 pixel. The first pointer gates both fills. Read the second pointer once after the first fill, so a remainder store cannot redirect the four-pixel loop. Unsigned products and left shifts preserve 32-bit wrap. The signed byte count is shifted before the loop tests.

Removing the owner-specific unroll override lets IDO generate the second loop from indexed C. The compiler emits 21 of 64 words directly with six unchanged relocation bindings. The remaining 43 guards cover register allocation and scheduling, down from 57. The return delay nop now belongs to the function. One alignment word follows.

[Verification](../../scripts/verify-framebuffer-clear.py) compared the raw and linked code with an independent pixel oracle. Each image passed 208 cases plus the black clear call at 0x10003A54, including its delay slot. Cases include null and shared buffers, all four residues, a pointer-table overlap and 292 x 216. SDK32 passed 52 null and fill pairs per profile at -O0, -O2 and -O3. Both bad alpha and wrong buffer controls failed as expected. The alias inventory passed at 795 names.

Against c167c1c4a only the init_39C0 compile command changed in the 3,877-line plan. Of 1,475 production objects only this owner changed. Its only difference and the only change in the independently linked and production ELF was the function size from 252 to 256 bytes. All 20,292 symbol addresses, the map, binary and progress CSV were preserved. All 5,919 linked functions match without drift and 132 assembly entries remain. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
