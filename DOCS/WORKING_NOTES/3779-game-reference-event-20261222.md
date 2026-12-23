# Reference event handler - 2026-12-22

func_15147D1C indexes D_8008A390 with the word at owner + 0x20. Its indirect call at 0x15147D4C passes an owner pointer, a signed 32-bit payload address and a byte command. Slot 2 at 0x8008A398 holds func_150DA50C. The retail Game scan found no direct JAL to this function. The state pointer comes from owner + 0x98.

Commands 0x44 and zero accept either a matching first word or a matching byte at offset four. The former copies the float at payload + 8 to state + 0x3C. The latter forwards the owner to func_1516972C. Command 0x2D swaps a matching endpoint for the other word and corresponding identifier byte. A first-word match takes priority when both endpoints match.

The compiler emits 56 words, a 24-byte frame and one JAL relocation. Seven guarded rows move the float store out of the return branch delay slot, restore the return address there and share the 0x2D constant across the command test. On the zero path the additional delay-slot write to at is unused. On the nonzero path it replaces the duplicate immediately before the comparison. Branch displacements account for the shifted block.

Raw and padded MIPS each passed 4,096 direct cases and 4,096 through the retail dispatcher, checking owner, payload, state, stack and callback arguments. The callback was intercepted at entry. SDK32 at -O0 and -O2 passed 65,536 cases per profile across all 256 commands. Mutations to endpoint selection, float destination and key comparison failed as expected.

The frozen 541-slot inventory has 324 assembly entries covering 255,144 bytes with 189 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,727 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
