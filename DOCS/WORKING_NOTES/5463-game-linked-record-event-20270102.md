# Linked record event - 2027-01-02

[handleLinkedRecordEvent](../../conker/src/game/generated_124920.c#L352)
(func_150F887C) now emits all 44 words and one call relocation directly.
The ledger previously carried nine rows, two of which also inserted a
return-address load. Scoping the index to the matched tag path, using
byte views of both headers and keeping an IDO label before the comparison
reproduce the retail registers and delay slots. The callback retains its
word-sized packet argument and reads the eighth pointer after writing
the first seven records, preserving the alias behavior in
[Note 1708](1708-linked-record-event-match-20261024.md).

The [verifier](../../scripts/verify-linked-record-event.py) compared fresh
IDO output with the fitted object and retail code. It replayed 3,240 guest
cases across all 44 words, 2,048 dispatcher cases and 81 fault pairs.
Native 32-bit runs passed 6,144 cases at each of O0, O2 and O3 with
11 negative controls. The replay isolates the helper and does not test
live gameplay. The other 15 functions in the primary unit were unchanged.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
