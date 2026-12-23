# Raptor camera callback - 2026-12-22

func_15130230 uses the byte at D_800B0DF0 + 15 to dispatch the camera pointer. Slot 25 in D_80089670 holds func_15107FE0 at ROM offset 0x22E194. No direct Game JAL was found.

When the player field query returns nine the callback clears state 2, requests state 8 and normalizes heading on a successful transition. It sets the two distances to 150, the third to 340, the offset to -6 and bit 0x800 in the word at +0x5F0. Other status values clear that bit. The final two queries short-circuit and control bit 0x10000 at +0x84 on either path.

The order of the stores recovered all 77 instructions and six call relocations directly from C. The retail assembly ends the function before three alignment words. The former assembly wrapper included these in the symbol size. Make now emits a 308-byte symbol followed by 12 zero bytes, preserving the entire 320-byte slot. Before production, the verifier predicted the object and ELF by changing only the size of this named symbol from 320 to 308. No guard was added.

Both raw and padded MIPS passed 2,048 cases directly and 2,048 through the full dispatcher each. Tests checked arguments, ordering, short-circuit behavior and the entire camera record. SDK32 passed 65,536 cases at each of -O0 and -O2, detecting changes to the status gate, distance and first query. All five callees were controlled.

The frozen 541-slot inventory has 314 assembly entries covering 252,384 bytes with 179 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved 1,474 other objects, the map and 189,088 protected bytes. The owner object and ELF matched the predictions exactly. All 5,737 converted functions matched with zero address drift. Of these, 4,009 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
