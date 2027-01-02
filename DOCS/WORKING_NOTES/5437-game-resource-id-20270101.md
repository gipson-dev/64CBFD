# Extended resource lookup

Starting from a452ff6f8, func_1513264C (createExtendedResourceActor)
now compiles the loop comparison at +0x23C directly. Both IDs are
unsigned halfwords. Their XOR fits in the signed index local and is
zero exactly when the IDs agree. The later four-slot initialization
resets the index. The limit check still precedes the next ID load.

Only word 143 changed in the raw 256-word function. The initial
comparison at +0x224 retains its operand-order guard. Applying the
same assignment to that comparison affected earlier register allocation.
The 72-byte frame and 37 relocation sites are intact.

## Verification

Run python3 -B scripts/verify-extended-resource-actor.py from the root.
The verifier checks the linked body, retail bytes and 26 calls including
delay slots. The lookup tests cover five IDs, matches at each of 100
positions and a full cycle without a match. All 505 cases passed for
both raw and fitted MIPS loops and the extracted C loop at O0, O2 and O3.
This tests lookup behavior only. No hardware or full gameplay run.

The padded object, private ELF and binary matched production. Targeted
Make retained 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions matched and the 67,108,864-byte US ROM
retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
Existing pointer warnings at lines 215 and 219 are outside this routine.

## Other comparisons

The display-list scans in func_15195868 and func_150DF920 still need
two guards each. Reusing the end-list local in the first scanner fixes
the branch direction but introduces another constant load. Type,
lifetime and compiler option trials did not clear either scanner.
