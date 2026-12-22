# Surface effect creator - 2026-12-22

Command 42 in func_1509D180 calls func_150FCFD4 at 0x1509D270 with the resolved actor, slot 255 and context 1. The creator requires actor byte 7 to be 255. It probes 100 units above the actor, falls back to the actor height on a miss and submits a second child only on a hit. The surface query follows generated_71820.c with nine signed vertex coordinates at offset 4.

The creator passes mode 43 to func_1513D2F0. This writes record byte 0x71, which func_1513CFE4 dispatches through D_80089D60[43]. The entry at 0x80089E0C points to func_150FD514, the remaining assembly routine in generated_129EE0.c.

## Matching and guard changes

IDO produces 336 words in a 456-byte frame with 27 relocation bindings. Twenty-four expected-word guards cover the scheduling of constants across the ground check, its unchanged epilogue target and the two 50-unit arguments. No words are inserted or omitted. Each guarded word was independently corrupted and rejected. In func_150FCF1C, declaring the signed source pointer before the three-float vector removed all four previous stack guards. All 37 words and five bindings now match directly. The net guard change is +20.

## Verification and port consideration

Both raw and adjusted MIPS code passed 2,048 creator cases with controlled query, audio, effect allocation and cleanup endpoints. A further 1,296 cases per build ran the distance dispatcher and linked evaluator. The native harness passed 65,536 iterations per optimization level at -O0 and -O2. Fourteen mutation runs failed as expected. All three arc burst tests passed.

Retail copies 92 bytes into the payload but initializes only the first sound handle. The zero-filled stack run left the second handle clear. Repeating with 0x5A fill passed 0x5A5A to the intercepted sound cleanup when func_150FDC2C ran immediately after creation. This establishes the data dependency in isolation. Check lifecycle initialization before porting this field or drawing conclusions about audible behavior.

The 541-slot inventory has 342 assembly entries covering 266,888 bytes with 203 frame candidates. Scoped Make ignored the shared Makefile and CSV timestamps and rebuilt the affected source with the updated guard table. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,709 converted functions matched with zero address drift. Of these, 4,002 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
