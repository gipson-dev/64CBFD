# Joint trail effect - 2026-12-22

func_150712AC calls func_150FE860 at 0x150712C4 with D_800D154C, slot 255 and context 1. This was the last assembly slot in generated_12BD10.c. The handler updates the attached counters, gets the frame axes and transforms three points through the selected joint. The last two points define the trail direction. Without a matrix, the origin uses a reflected horizontal unit vector, a 34-unit radius and a 49-unit vertical offset. The default direction points along positive Z.

The main effect consumes two float draws followed by unsigned opacity. The code reads the matrix bank again after submission. A missing bank or state nibble 15 suppresses the trail and the optional burst. The trail receives the original joint matrix.

IDO generated 216 words with a 272-byte frame and 31 relocations. Twelve guard rows move the threshold load, schedule the direction store and axis reloads, and account for two extra delay slots in the 218-word retail function. The conversion adds a guarded match. Recovering the original compiler schedule remains open. All twelve individual stale-word mutations were rejected.

The raw and guarded MIPS variants each passed 2,048 cases from the caller setup through its delay slot and return with the linked counter helper. Controlled axes, transforms, RNG and submissions covered the threshold boundary, all state bytes, both burst choices and loss of the bank during submission. Native tests passed 65,536 cases each at -O0 and -O2. Twelve mutation runs trapped as expected.

The 541-slot inventory now has 347 assembly entries covering 272,232 bytes with 208 frame candidates. Scoped Make ignored Makefile and shared CSV timestamps and consumed the updated guards when rebuilding this source. The CSV gained only the twelve rows for this function. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,704 converted functions matched with zero address drift. Of these, 3,998 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
