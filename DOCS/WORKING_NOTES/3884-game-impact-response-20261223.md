# Impact response selection

The four retail calls at 0x1506AB48, 0x1508249C, 0x15195634 and 0x151D5028 ignore the result. The dispatcher accepts a nullable actor, three vector pointers, a byte channel and a context. The last caller remains in assembly. The three C callers now agree on the signature, including the null direction passed by func_1506AAE0.

A world hit uses the basic burst. Actor hits first require an attachment, a usable state and a nonzero counter. The actor kind selects a burst, a paired response or a random gate. Keeping the world and default assignments separate reproduced the retail branch layout.

IDO emitted 139 words with a 40-byte frame and ten relocations. All 115 switch destinations matched retail relative to the function. Two relocation guards bind the compact table at +0x264 to jtbl_800A4650_game. The existing func_1513A5E0 literal guard now expects +0x430 after the table. No scheduling corrections were needed. The padder rejected a stale word and a stale relocation. All four padded objects matched their baselines privately.

The independently relocated raw and padded routines matched the retail instructions. Unicorn recorded 10,240 retail cases across all 256 actor kinds, eight actor conditions and five random values. Native 32-bit C reproduced the helper order and checked arguments at -O0 and -O2. Both builds rejected mutations to case 173 and the random mask. Helpers were instrumented. Visible gameplay remains untested.

The separate func_15138C80 experiment stays in assembly. A private test initially retained its pragma, so that result was discarded. With the pragma removed, a pointer spill or an extra saved register still changes the code. Check the source for residual assembly references before comparing candidate objects.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,828 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 223 remaining assembly functions occupy 185,352 bytes with 84 frames for further review.
