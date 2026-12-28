# Game sprite packed counter scheduling - 2026-12-28

[updateSpritePackedCounter](../../conker/src/game_1944C0.c#L854) (func_15168B44) emits 11 of 26 words directly, up from six in [Note 388](388-game-packed-counter-state-match-20260928.md). Five guards were removed. No new offsets were added.

The signature matches the SpriteFrameState pointer used by callback table D_8008C9C8. Slot 2 selects a packed counter view at offset 0x14. A nonzero low count is decremented from the original snapshot. The callback stores the cleared low half, sets the timer to 30 and then publishes the merged word. With a zero low count, the high half must be strictly less than the available byte. Equality clears the timer and leaves the byte alone.

The raw compiler output uses a nontrapping 32-bit add of -1 followed by truncation to 16 bits. Retail masks before decrementing. For every nonzero low half the resulting low bits agree, and neither version uses the decrement on the zero path. The remaining guards account for register choices, the subtraction and mask schedule and the operand order of the integer OR. The function has no frame or relocations.

## Verification

- Run `python3 -B scripts/verify-sprite-packed-counter-scheduling.py` with the production build, US image and Unicorn. The verifier checks the actual table slot, the two dispatch windows from 0x15167E80 and 0x151689D4, and the 104-byte linked function against the ROM.
- Raw and fitted MIPS each passed 2,288 cases through both dispatch windows. The checks compare the order, address, width and value of every sprite write and all 184 bytes of the test record. The surrounding caller logic and live gameplay were not exercised.
- Each native profile at -O0, -O2 and -O3 passed 262,144 cases with all low and high halfword values represented. All three profiles detected an inclusive comparison and an increment replacing the decrement.
- The other 41 raw functions retained their bytes and relocations versus b6678c746. All 768 native aliases are distinct. The prior IDO pointer warning at line 391, unrelated native return warnings and duplicate Make recipes remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
