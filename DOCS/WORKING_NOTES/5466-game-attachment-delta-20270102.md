# Attachment callback exits - 2027-01-02

[updateAttachmentPositionDelta](../../conker/src/game/generated_11C2B0.c#L474)
(func_150EFA4C) now emits 50 of 77 words and bindings directly.
Building on [Note 5049](5049-game-attachment-update-return-20261230.md),
the missing-matrix and disabled paths each end with a separate return
label. IDO folds the jumps and materializes the return value at offsets
0x110 and 0x120. Four expected register words changed within the old
guard offsets. The 24-byte frame and all five relocations are unchanged.
The remaining 27 rows keep this function in the guarded count.

The [attachment oracle](../../tools/tests/game_attachment_position_delta_150efa4c_oracle.py)
compared the reassembled original, fresh IDO and fitted code across
2,324 cases and three address layouts. It covered 75 words, with the
original unreachable offsets 0x100 and 0x114 preserved. It checked 252
alias cases and 133 fault boundaries. Exact fault-prefix checks apply
to fitted code. Raw floating-point exception behavior and live gameplay
were outside the replay. Native 32-bit runs passed 32,768 cases at each
of O0, O2 and O3 and rejected 14 mutations. The other 41 primary functions
compiled unchanged. Both companion units and their literal pools passed.

For the paired animation timer (func_1507E2B0), an unsigned comparison
against 1U at actor byte 0x6C reduced the positional mismatch count from
18 to 14, but changed the first gate to use the assembler temporary and
did not recover the shared state register. The positional score is not
the ledger row count. The ten existing rows and source remain intact.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
