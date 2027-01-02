# Extended resource actor matches directly

At b76cbe8d7 the initial ID comparison in func_1513264C
(createExtendedResourceActor) required one guard. Reuse the allocation
context after its last use to hold the descriptor ID during lookup.
No calls or writes to the descriptor occur during traversal. Both IDs
are unsigned halfwords, so the signed difference fits in the range
-65535 to 65535. The index local is initialized again before slot clearing.

Only word 137 changed in the raw object. IDO emits 0x108B0007 at +0x224.
All 256 words and 37 relocation sites match directly. The frame remains
72 bytes. The verifier now requires zero ledger entries for this routine.

## Checks

Run python3 -B scripts/verify-extended-resource-actor.py. The verifier
checked 26 direct calls with their delay slots and compared the bound
body to the linked and retail bytes. All 505 lookup cases passed on
MIPS and at each of O0, O2 and O3 for the extracted C loop. These
tests cover the bounded lookup, including a cycle. Full gameplay and
hardware behavior were not tested.

The private object, ELF and binary matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked functions matched. The complete 67,108,864-byte US ROM
retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

A separate private screen of func_151B70B4 reduced the comparison
differences from three to two. The endpoint load and copy registers
still differ. That source remains unchanged.
