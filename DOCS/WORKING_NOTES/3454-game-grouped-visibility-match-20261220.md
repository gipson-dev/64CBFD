# Note 3454 - Grouped visibility and view draw lists

## Behavior

The direct retail call at 0x1501929C in func_15019130 passes mode zero and ignores the return value. The recovered loop resets each active view's list, tests individual 160-byte records, updates near and far alpha and submits an entire group if any member qualifies. The high nibble of the leader's group byte gives the number of following records.

Skipped members can retain prior scratch distances. The MIPS comparisons seeded the stack with 0xA5 and observed the retained pattern in 512 of 1,024 cases. An uninitialized automatic value in C has no portable guarantee. Host code must decide how to handle those entries before reusing the routine. The sole observed caller uses mode zero. The emulator also exercised adjacent mode bytes.

## Matching and checks

The 240-byte frame and all five call positions match. The raw compiler emitted 447 words. A guarded scheduling change moves the opaque alpha store before its branch and copies the common visible-mask load into the delay slot. The 26 expected-word rows include 18 crossing branch displacements, two words for that store and branch, a relocated camera load pair, two commutative adds and two spill offsets. The final slot matches all 448 retail words.

The unguarded owner passed 1,024 MIPS comparisons using controlled helpers. The 32-bit native harness passed 1,024 cases at each of -O0 and -O2 using initialized distances. Tools commit fa8dd3ba tests all 16 group lengths, skipped members, signed distances and the far fade boundary. All 68 selected tests passed. Visual gameplay remains untested.

Predicted, isolated Make and production ELF SHA-256 agree at `411d0ca5ad381c0b3f7ab37be222dede15223dd687205fb06ac1777c10b3c72e`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol records moved.
