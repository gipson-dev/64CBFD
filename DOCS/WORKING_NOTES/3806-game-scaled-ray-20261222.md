# Scaled ray intersection - 2026-12-22

The only direct call is at 0x15081B40 in func_15081690. The caller passes origin and direction from its stack, the actor in s2, hit outputs from s4 and s5, and distance outputs at stack offsets 0x114 and 0x110. The decompressed image has no aligned pointer to func_15081C20.

The routine scales Y by actor field 0xDC, normalizes the direction and intersects a sphere centered at the actor position with signed height offset 0xD6 and radius 0xD2. Only a successful intersection rescales the hit heights with field 0xE0 and recomputes both distances. A failed intersection may still have written outputs.

IDO emits 122 words and four calls with the retail 128-byte frame. Twelve guards move independent argument setup and loads and restore the conversion delay NOP. The complete instruction multiset differs only by that NOP. In func_15084C30 a float temporary for the unsigned remainder recovers the compiler's conversion register. All 32 words now match directly, removing 14 guard rows. The net change is two fewer rows, leaving 93,530 across 1,732 functions.

Starting at 0x15081B1C, retail, raw and padded MIPS used the actual normalization, intersection and length routines. All 270 cases agreed on return value, hit buffers and distance words, including 58 successes. SDK32 tests at -O0 and -O2 each checked 81 cases with controlled helpers and 4,096 actor ID and divisor cases. Both builds rejected changes to the height offset, second hit scale and actor ID.

The frozen 541-slot inventory has 295 assembly entries covering 244,684 bytes with 160 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,756 converted functions matched with zero address drift. Of these, 4,024 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
