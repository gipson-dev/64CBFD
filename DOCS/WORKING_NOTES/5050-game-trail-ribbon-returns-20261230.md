# Game trail and ribbon returns

Both callbacks smooth the preceding joint. After the final successful store, a named jump to the adjacent return gives IDO a basic block boundary. IDO folds the jump and loads 1 into v0 in the branch delay slot at word 225 for the trail and 293 for the ribbon. A shared exit changed the slot lengths. The two new labels preserve the existing failure paths and the floating-point operations.

| Callback | Direct words and bindings | Guard rows | Frame |
| --- | ---: | ---: | ---: |
| [Append trail point](../../conker/src/game/generated_1FA770.c#L1556) | 185 to 229 of 235 | 50 to 6 | 120 bytes |
| [Update ribbon joint](../../conker/src/game/generated_1FA770.c#L1660) | 243 to 291 of 307 | 64 to 16 | 176 bytes |

All 92 removed rows modified output. The remaining rows are unchanged. Each callback still has four literal bindings, leaving two other guarded words on the trail and twelve on the ribbon.

## Verification

- Rebuilt the owner and its three literal providers. The other 47 raw functions retained their bytes and bindings. The fitted object and private ELF matched the baseline byte for byte.
- Adapted the guest and native harnesses from [Note 3049](3049-game-trail-append-match-20261214.md) and [Note 3050](3050-game-ribbon-update-match-20261214.md) privately. Replaced historical input checks with current raw, fitted and baseline ELF comparisons. Checked each literal value and its current pool offset (100 and 104 for the trail, 108 and 112 for the ribbon). The bound raw differences were exactly the remaining nonliteral offsets.
- Trail passed 694 profiles across three streams and 1,407 interrupted runs. Word 226 was unvisited. Ribbon passed 874 profiles across three streams and 1,896 interrupted runs. Words 53 and 153 were unvisited. No hardware acceptance is claimed.
- Native SDK32 tests used 320 trail and 400 ribbon vectors directly and through the dispatcher at -O0, -O2 and -O3. All 51 negative-control runs rejected the mutated behavior.
- Production preserved all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5050-private. No host or assembly changes were needed.
