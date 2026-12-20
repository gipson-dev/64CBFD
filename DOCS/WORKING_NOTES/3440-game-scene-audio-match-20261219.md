# Note 3440 - Scene audio

## Behavior and caller

The scene loader func_15007B3C calls func_150000B0 at ROM 0x35330. The caller now declares the void signature explicitly. The recovered routine replaces the placeholder and commented decompiler listing in game_2D4B0.c. It reads a 14-byte scene audio record at offset 44, applies the track 1 to 70 override and selects a policy through five entries at ROM 0x2364F0. Mode 4 can promote a secondary track that is already active.

The routine compares two requested tracks with up to three current tracks. It refreshes masks and levels for retained tracks, retires surplus tracks in reverse order and replaces or stops remaining tracks. The null-scene path follows retail by setting both IDs to zero and leaving their masks unset. Tests used positive active IDs, consistent with the nonzero start gate in func_1000D96C.

## Direct match and validation

All 396 words at ROM 0x2D560 through 0x2DB8F match directly from the complete translation unit with a 112-byte frame. No word patches were added. The Makefile binds the switch table to D_80091A30. The three adjacent functions kept their bytes and relocations. The caller object remained identical.

The standalone trial differed in four stores in an unrolled loop. Compiling the complete file reproduced their order. The actual func_1000B548 query scans 12 records and returns at most three valid IDs. Its output leaves at most three slots to fill, so the unrolled group of four is never entered.

Retail and reconstructed MIPS agreed in 4,096 cases with the actual 240-byte query, covering counts zero through three and modes zero through seven. The harness checked the helper arguments, stack and saved registers, reset fields and absence of four-store loop execution. Native GCC at -O0, -O2 and -O2 with UBSan replayed the same fixtures using a modeled query. Tools commit 64e17def covers all 13 input counts with and without the override. All 54 tests passed. Other audio helpers were simulated. Audible output and live scene transitions remain untested.

The independent comparison accounted for three reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `270789bc54a010abe38511e967c824dd5582ef721bc7fceb5b62588ab9a7afa9`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,392 / 5,513 (97.81%). Game 4,719 / 4,840 (97.50%). All 121 remaining differences are in Game.
