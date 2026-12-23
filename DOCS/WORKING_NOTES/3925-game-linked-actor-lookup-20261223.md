# Linked actor lookup - 2026-12-23

func_1507515C returns the first of 26 actors with nonzero interaction_state, an ID other than 0xFF and an unk65 link equal to the owner's one-based slot. A failed search returns NULL. The signature assumes that owner belongs to D_800CC2D0.

## Caller review

The aligned Game scan found three JAL sites and no literal entry pointer in the decompressed image. func_15070300 calls at 0x150703C8 and reads offset 0x31C from the result without a null check. Preserve that precondition when recovering the caller. func_1507D754 at 0x1507D9A8 checks for a result before issuing an effect. func_150FB8C0 at 0x150FB914 checks the result and its state pointer.

## Matching and tests

IDO reproduced the two opening iterations and four-way unrolled loop. All 166 raw words match after relocation. Six guards bind three HI16/LO16 pairs to retail aliases for slot one, ID and link byte. Three trailing zero words remain alignment. Changing only the function symbol size from 676 to 664 in frozen copies predicted both the production object and ELF exactly.

Private tests under conker/build/asm-3925-private ran 832 input combinations through the three retail JAL instructions and delay slots. All 2,496 returns agreed across retail, raw and padded MIPS with no actor array changes. Coverage includes every owner and matching slot, multiple candidates, inactive records, excluded IDs and misses. Tests stopped at the return address. They do not establish gameplay behavior after a miss. Native 32-bit -O0 and -O2 runs matched the 9,984-byte trace and detected a shorter scan and reversed ID test.

The other 1,474 objects, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,872 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 179 remain in assembly totaling 140,244 bytes.
