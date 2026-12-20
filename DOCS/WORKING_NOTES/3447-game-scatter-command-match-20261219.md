# Note 3447 - Scatter command

## Behavior and caller

Command 7 in func_1509D180 passes explicit coordinates when record[1] is 999. The caller now uses struct17 and a typed prototype. Its compiled object is identical. Other selectors still dispatch to func_150E81A8.

The alternate CBFD-Recompiled draft helped identify the loop. Retail reads player heading as a float and indexes fifteen offsets, velocity coefficients and size groups. After the fifteen submissions it dispatches the point effects, emits a directional burst and copies the point into the follow-up record at offset 40 only when allocation succeeds. The host branch explicitly preserves the float draw before the integer draw.

## Match and validation

IDO emits 413 words and a 392-byte frame. 380 words match directly. The 33 relocation-aware guards permute independent setup instructions within words 38 through 107. The loop and both floating-point multiplies now match directly. The compact constant pool starts at D_800A0F04, nine floats before the previous anchor. All 80 bytes match the linked pool. The other two functions retain their resolved code and constant addresses. ROM 0x10C170 through 0x10C7E3 matches in full.

Retail, raw and guarded MIPS agreed across 1,024 inputs with simulated helpers. Native 32-bit checks at -O0 and -O2 each covered 1,024 cases with modeled tables. Tools commit 8b4461fb tests the linked command handler, both allocation outcomes, selector fallback and random draw counts. All 61 tests passed. Gameplay rendering remains untested.

The independent comparison accounted for 23 reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `3ec8e11efb5ebd9e5fefd133ddb8885a874441ae65693f4910647a647ea87be4`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,399 / 5,513 (97.93%). Game 4,726 / 4,840 (97.64%). All 114 remaining differences are in Game.
