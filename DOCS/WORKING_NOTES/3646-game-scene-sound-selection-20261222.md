# Scene sound selection - 2026-12-22

[func_1511DD98](../../conker/src/game/generated_142560.c) occupies 117 words at extracted offset 0x14B248 with a 40-byte frame. Its only direct caller, [func_1511DF6C](../../conker/asm/nonmatchings/generated_142560/func_1511DF6C.s), passes the scene record and actor at 0x1511E548. The switch uses the record type at +0x54 and tests the actor ID at +4 for 0x3B and 0x80. Some cases submit an extra sound before the main one. Two paths use the low bit of the random draw.

## Relocations and jump tables

The compiler produced the complete switch. All 54 compact targets at .rodata+0x12C have the same offsets within the helper as the table at 0x800A3218. The padder binds the HI16 and LO16 references at +0x44 and +0x4C to jtbl_800A3218_game. These two new entries in [the patch CSV](../../conker/retail_word_patches.us.csv) preserve the existing data layout. No scheduling or register patches were added.

The 216-byte table moves the compact table for func_1511E780 from +0x12C to +0x204. Only its expected low addend changes in the existing binding at +0x174. All 14 entries still resolve to their retail offsets relative to that function. Its retail table remains at 0x800A331C. All other rows were preserved.

## Validation

The nine raw relocations were resolved and all 468 bytes compared with the extracted image. The MIPS harness executed the caller block from 0x1511E534 through return at 0x1511E550 in 928 cases, covering every table entry, out-of-range types, eight actor IDs and both random outcomes. It captured call order, sound ID, volume and additional parameters. Native runs at -O0 and -O2 passed 1,856 cases and rejected 16 mutations. Random draws and sound submissions were controlled. Audible playback and full caller execution remain unverified.

The shared CSV triggered 719 compiler commands. All 1,475 inventoried objects retained their original bytes. IDO emitted numerous warnings about carriage returns, mostly in include/functions.h. No warning identified generated_142560.c. The linked recount found 5,550 exact C functions including 4,877 Game, with zero drift and zero differences. All 189,088 protected bytes, the map and the linked ELF remained unchanged. The motion, fade and lift regression suites passed. [Independent US ROM verification](../../scripts/verify-us-rom.py) matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Remaining assembly in this file

func_1511DF6C is the last assembly include. Its 517-word body allocates a 16-byte state block, animates the scene record, checks actor eligibility and proximity, and calls this helper before func_151D6970. Preserve the two 16-bit phases and the scale transitions. A private reconstruction has no matching credit.
