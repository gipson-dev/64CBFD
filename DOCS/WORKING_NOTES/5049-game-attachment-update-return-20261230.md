# Game attachment update return

[func_150EFA4C](../../conker/src/game/generated_11C2B0.c#L474) now emits 48 of 77 words and bindings directly, up from 35 in [Note 2194](2194-game-attachment-position-delta-callback-match-20261108.md). All five relocations and the 24-byte frame are unchanged.

The adjacent attachmentUpdated label gives IDO a basic block boundary after the successful transform and flag update. The compiler folds the jump and loads the success value in the branch delay slot. Combining the returns moved the two failure branches. Keeping them separate removed 13 modifying rows and changed three expected words within the original guard offsets. All 29 remaining guards still validate the compiler output before normalization.

## Verification

- Compared both raw owner builds, including the other 41 functions. Rebuilt the ring motion and attachment burst literal objects, checked the math pools and reproduced the padded object and private ELF byte for byte.
- Reassembled the original callback from 11C2B0.s and ran the Note 2194 oracle against original, raw and padded code. The 2,324 cases covered all 256 index and flag byte values and three layouts. The oracle also checked 252 alias cases and 133 access boundaries. Literal fault-prefix comparisons apply to the original and padded streams. Raw FP exception equivalence was outside this test.
- The native harness passed 32,768 cases each at -O0, -O2 and -O3 with trapping UBSan. All 14 negative controls were rejected.
- The focused production build preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5049-private. No host code or retained assembly changed.
