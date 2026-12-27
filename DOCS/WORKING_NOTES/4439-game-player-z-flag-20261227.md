# Player Z flag callback

updatePlayerZFlag (func_150F33B0) reads the first player record's Z coordinate at D_800DBFF0 + 0x300. It clears bit zero at record offset 0x4F below -2000 and sets it otherwise, including equality and unordered comparisons. The US image contains the callback pointer at file offset 0x22DB40. No aligned direct JAL was found. The dispatcher was not exercised.

Narrowing the cleared value to u16 before the byte store preserves the old mask result. IDO now matches the set path, including the branch delay load. The remaining two guards at 0x28 and 0x30 change the AND result and store source from t9 to t8. The raw match improved from 14 to 16 of 18 words with both relocations intact. No new compiler-only credit.

## Verification

Run [the callback verifier](../../scripts/verify-player-z-flag.py) with `python3 -B scripts/verify-player-z-flag.py` under WSL from the repository root.

- The verifier rebuilds the unpadded owner and checks both remaining differences. Retail and raw IDO with the linked address pair each passed 1,792 MIPS cases covering every flag byte at seven Z values, including adjacent floats, infinities and NaN.
- SDK32 native builds passed 1,280 cases each at -O0, -O2 and -O3. The verifier rejected three mutations of the threshold and masks.
- The private 12-function object and independently linked ELF were byte-identical. Focused production Make preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. Existing duplicate recipe warnings remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,938 guard rows cover 1,061 Game, 57 Init and one Debugger function.
