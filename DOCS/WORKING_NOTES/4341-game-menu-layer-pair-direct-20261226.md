# Menu layer pair directly from C

[Note 2533](2533-game-menu-layer-pair-replacement-guarded-byte-match-20261118.md) documented six scheduling guards for func_150B77A8. The native alias is replaceMenuLayerPair. Initializing the two position fields before the other descriptor fields brings the 170.0f constant setup forward. The release and construction calls remain in order, and the second layer still inherits the first descriptor with its selective overrides. All 93 words and 15 relocation sites now match directly.

Run python3 -B scripts/verify-game-menu-layer-pair.py with the tools submodule available. The verifier compiles the current owner, compares raw and fitted function bytes and relocations, then checks the bound words against both the ELF and US image. Each stream passed 256 cases with all 93 words covered, plus 256 command 8 cases through the original dispatcher and switch table. The three streams agreed at 171 memory access boundaries. SDK32 passed 256 cases per optimization profile and rejected six mutations. Guest tests check all 60 descriptor bytes. Native tests credit the 44 initialized bytes. Other menu commands and live gameplay were outside this check.

All 20 neighboring functions retained their raw code and relative relocations. Independent padding and assembly with the switch table reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,304 guard rows remain across 1,196 functions, including 1,137 Game, 58 Init and one Debugger function.
