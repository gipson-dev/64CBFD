# Game directed textured quads

[createDirectedTexturedQuads](../../conker/src/game/generated_10EF60.c#L29) (func_150E1AB0) now emits all 153 instructions directly. This retires the ten guards from [Note 2991](2991-game-textured-quad-factory-guarded-match-20261211.md). The 28-argument interface, both wrappers, 72-byte frame and six relocation sites are unchanged.

Writing the horizontal differences directly in the yaw and pitch expressions lets IDO share the subtractions and spill them at sp+0x2C and sp+0x30 across the yaw call. Keeping width and height as unsigned 32-bit values through the last-texel subtraction and narrowing after the five-bit shift recovers the remaining six instructions. The vertex format still stores 16-bit texture coordinates.

## Verification

- Run `python3 -B scripts/verify-directed-textured-quads.py` after building. The verifier compares the raw object and relocations with production, checks the bound bytes against the ELF and US image, and exercises the original caller slots.
- Both private and installed runs passed 1,056 cases per guest stream with complete machine state and trace comparison. Execution reached 152 words. Word 116 is checked by literal equality.
- At each of -O0, -O2 and -O3 the native test passed 384 direct cases and 128 through each of the two wrappers. The -O2 run rejected four mutations covering texture width, loop count, yaw sign and distance. A separate C comparison agreed on the stored coordinate for all 65,536 possible input dimensions.
- The entire eight-function object was identical. Focused Make preserved all 1,475 object hashes, the ELF, map, binary and progress CSV. Duplicate recipe warnings remain. No visual or gameplay test was run.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,479 guard rows remain across 1,011 Game, 57 Init and one Debugger function.
