# 3322 — Two sprite rows

`func_151C9DE8` calls `func_151CCF08` at 0x151C9E70 with an owner, byte slot, signed byte kind and byte channel. Removing redundant masks from the two unsigned byte arguments preserved the caller's compiled instructions and relocations with the new declaration.

The function submits two rows of four sprites to `func_1515548C`. Each row uses the same four resource IDs. The Y coordinate changes from -90 to 92, the second row adds flag 4, and the copied mode changes from 4 to 5. Each successful allocation receives an 88-byte state record at offset 0x70. An allocation failure skips only that copy.

IDO emitted all 199 instructions and a 312-byte frame. The linked raw function matched 133 positions. The remaining 66 expected-word guards reorder the setup instructions at indices 58 through 123. The private dependency check compared register producers, final writers and stack byte destinations. Four guard entries touch relocations. There are ten relocation sites and no inserted or omitted words. All 45 other object functions stayed unchanged. Five paired link layouts passed and the padder rejected stale word and relocation inputs.

Across 1,024 cases the guest tests exercised all 256 success masks for four signed kind values. Retail, compact and padded code reached 196 of 199 instructions. The other three handle a negative source during unsigned conversion, outside the column range 0 to 3. Native i386 GCC at -O0 and -O2 reproduced all 1,638,400 bytes of observations with simulated helpers. The comparison covers initialized descriptor and state fields. Gameplay remains unverified.

The predicted link, isolated Make build and production ELF share SHA-256 `fb5300c0116edd7208e273d2a0d796124f9922e2faf213362392b0cf0defa533`. No symbol positions moved. All 5,947 other checked slots and 189,088 protected data bytes stayed unchanged. All 769 tests passed.
