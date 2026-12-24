# Signed Game arithmetic - 2026-12-24

The 21 marked Game slots contain 167 signed arithmetic encodings. Eight are additions with zero that cannot overflow. The remaining 159 need operand analysis before substituting wrapping operations. This refines [Note 4107](4107-assembly-decisions-20261224.md). An opcode alone does not prove authorship or overflow during gameplay.

The local control-flow walk includes delay slots and covers 153 of the encodings. It follows both outcomes of unresolved branches, so coverage here means a structural path exists. The guest test executes the other 14 through the following entries.

## Private returns

At 150A751C a positive amplitude takes six jumps to 150A76F0. Each sets v0 to the next continuation. Across all 256 input angles the test saw all four return sites and checked each sequence of six destinations. This reaches the additions at 150A75DC, 150A7610 and 150A7640 that a slot-local walk misses.

## Script interpreter

Starting at 150ADAF0 with selector zero, synthetic records make a local call, reserve a frame and dispatch through the original operation table at 80088628. The tests exercise all eleven signed sites in this slot, including two helpers reached through the built-in table at 800886A4.

| PC | Operation | Input producing overflow |
| --- | --- | --- |
| 150ADE24 | Add | INT_MIN + (-1) |
| 150ADE30 | Subtract | INT_MAX - (-1) |
| 150ADE6C | Negate | 0 - INT_MIN |
| 150AE208 | Add in branch delay slot | INT_MAX + 3 |
| 150AE24C | Subtract in branch delay slot | INT_MIN - 3 |

Each boundary case raised Unicorn MIPS exception 21 before publishing the result. The five ordinary controls returned normally. In five separate in-memory trials, changing just the relevant ADD or SUB to ADDU or SUBU removed the exception and failed the test. No claim is made that retail scripts supply these extreme values. Preserve the interpreter's exception behavior and the private return convention in future conversion attempts.

## Verification

Run from the repository root with Unicorn installed for guest execution.

```sh
python3 -B scripts/verify-assembly-inventory.py --decisions --boundaries --registers --interiors
python3 -B scripts/verify-signed-arithmetic.py
python3 -B scripts/verify-mixed-geometry.py
```

All 541 inventory slots passed. Only the 21 signed arithmetic decisions changed from Note 4108. Both retail and linked images passed the 266 new cases and 1,211 geometry regression cases each. Production inputs and conversion counts are unchanged.
