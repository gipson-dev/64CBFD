# Attachment event handler - 2026-12-22

func_15147D1C selects slot 15 of D_8008A390 when the word at owner + 0x20 is 15. The indirect call at 0x15147D4C forwards the owner, a 32-bit payload address and a byte command. The only aligned pointer to func_150D49C0 is at ROM 0x22EE8C. No direct Game JAL was found.

Commands 0, 3 and 0x2E call func_1516972C when either the actor pointer or the identity byte matches. Command 0x2D compares the current actor against the two endpoints in order. A match installs the opposite actor and identity before calling func_1503195C. Actor type 0x48 selects key 0x7A. Other types use 0x79. The result for ordinal zero becomes the attachment field at link + 8.

Writing the link on the left of both pointer comparisons recovered the retail load order and branch operands. IDO emits all 72 words with the 32-byte frame and three JAL relocations. The raw linked function and padded object match retail without any word guards. The guard CSV is unchanged.

Raw and padded MIPS each passed 4,096 direct cases and 4,096 through the dispatcher. Controlled callees checked update order, arguments, return storage and preservation of the link across a clobbered v1. Cases covered duplicate endpoints, identity-only matches and unrelated commands. SDK32 at -O0 and -O2 passed 65,536 cases per profile and caught independent changes to the command, key and swapped identity. The cleanup and lookup implementations were outside this fixture.

The frozen 541-slot inventory has 318 assembly entries covering 253,604 bytes with 183 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,733 converted functions matched with zero address drift. Of these, 4,006 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
