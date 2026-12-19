# Note 3398 - Angle motion and sound

## Recovery

The callback at ROM 0x22DA8C uses the signed upper half of the control word to select a turn or oscillation. Commands zero and one reverse the direction when the phase permits. The lower half indexes a 12-byte sound record. Two signed sound IDs select the transition effects. Existing readers retain the first ID at offset zero. Mode 3 checks the lower bound before the saved origin, which matters when the origin is below 260 degrees.

## Verification

All 308 words at ROM [0x14BC30, 0x14C100) match in production. After resolving relocations, IDO matched 302 directly. Six guards change v0 to v1 and two bind the second jump table to 0x800A331C. All 14 destinations match. Other owner text and relocations stayed identical.

Tools commit `f215bf80` checks the linked slot, constants, callback pointer, full actor bytes and helper traces. Raw and linked MIPS and native 32-bit GCC builds at -O0 and -O2 passed 1,536 fixtures each. Helpers use controlled sine and random results and record sound calls. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `27e8772f01dbc662b1bc5fc71115dbc8c3b3eaac9d8414e53c83c02ef966daee`. Twenty-one symbol entries changed order. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,351 / 5,514 (97.04%). Game 4,678 / 4,841 (96.63%). All 163 remaining differences are in Game.
