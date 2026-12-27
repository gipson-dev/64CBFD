# Game actor script field scheduling

[executeActorScriptFieldCommand](../../conker/src/game_A28B0.c#L2296) (func_15079B30) handles script opcode 0xC0. It resolves an actor index before selecting the counter or special field. The field switch now keeps the saved actor and index in cases 4/5, the heading in case 8 and the combined 16-bit value in case 9.

These scopes recover 19 of 29 guarded positions. The remaining ten cover six opening selector instructions and four relocations for the two switch tables. The original 48-byte frame, all 72 bindings after fitting and the raw instructions and bindings of all 209 neighboring functions were verified. The retail invalid-field path still uses the prior counter pointer at sp+0x28. The host path continues to reject invalid fields.

## Verification

- Run `python3 -B scripts/verify-15079b30-script.py` under WSL. The verifier compiles the live source using the production IDO recipe, checks each ledger word and binding and reconstructs the two jump tables from all 18 text relocations. They reference 17 distinct destinations.
- The original, linked and independently relocated compiler streams agreed across 240 cases each through the script interpreter. The checks compare helper calls, both actor records, scratch bytes and the reused stack pointer slot. Native SDK32 checks passed at -O0, -O2 and -O3.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing pointer and duplicate recipe warnings remain. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

84,304 guard rows remain across 941 Game, 56 Init and one Debugger function.
