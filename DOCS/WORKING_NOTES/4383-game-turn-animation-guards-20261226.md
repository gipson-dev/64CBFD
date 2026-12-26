# Turn animation row address matches directly from C

Game function `func_15056A00` now has the native alias `selectTurnAnimation`. It uses the same ten-byte row type for the magnitude thresholds and the selected animation. The index is 0, 2 or 5 plus 3 or 4 according to the wrapped heading difference. This keeps it within the row. The sentinel check and the second load after the actor reset remain separate because the actor and table can overlap.

IDO now emits the retail ADDU at +0x80. The compact object changed only at that instruction. Nine register corrections remain in the 66-word function, down from ten. The two table relocations and both flag stores remain intact. No additional compiler-only function is counted.

Run `python3 -B scripts/verify-game-turn-animation.py` under WSL with the tools submodule. It uses the production preprocessing and IDO recipe and the Note 2090 reference model. The retail, raw and fitted bodies passed 11,294 threshold and data cases, 4,224 alias cases and 512 cases across both caller windows. The 2,560-byte real data window is hash checked and does not establish the table's declared length. Native 32-bit tests passed all 65,536 magnitude and row combinations through direct and typed calls at each of -O0, -O2 and -O3. These checks cover the function and call windows only.

The other 88 functions in the padded unit retained their code and relocations. The production object matched the private build and 1,474 other object hashes stayed fixed. The independent and production links reproduced the baseline ELF byte for byte. The map, decompressed image and progress CSV were unchanged. IDO still warns about pointer and integer combinations in two unrelated routines. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,783 guard rows remain across 1,167 functions, including 1,109 Game, 57 Init and one Debugger function.
