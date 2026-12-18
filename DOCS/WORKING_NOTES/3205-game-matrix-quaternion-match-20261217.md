# 3205 - Matrix to quaternion

This completes the private work in [Note 2946](2946-game-matrix-quaternion-private-qualification-and-build-cleanup-20261208.md). The routine at `0x15049CB8` takes a 4 by 4 float matrix and writes a scalar-first quaternion. It compares one plus the rotation trace against 0.01. The fallback chooses the largest diagonal with strict comparisons and cycles through the other axes. Both paths write one component before reading the remaining matrix entries. That order matters for overlapping buffers.

## Code generation

The former 138-word draft exceeded the 137-word slot. Using two-dimensional indexing and reading the selected diagonal after the second comparison recovers the saved output pointer in S0 and the 96-byte frame. The compiler emits 136 words with the regular owner profile and library calls to `sqrtf`.

Seven expected-word checks retain 129 raw words unchanged. Three adjust the first path's exit and branch distances, moving the final store before the jump and inserting the return-address reload in its delay slot. Four move two matched spill and reload pairs by four bytes. No instructions are omitted. All six relocation sites match after padding. The complete 548-byte routine matches the original under five symbol placements including the retail placement.

## Verification and limits

- All 595 guest cases passed for retail, raw and padded code, exercising all 137, 136 and 137 words respectively. The 32-bit native harness passed 586 cases at each of three optimization levels with strict aliasing, LTO and trapping UBSan. Five intentional changes were detected.
- Retail `func_15038620` calls this routine at `0x150397B0` and `0x150397BC`. Tests checked both argument setups and ran 180 additional cases using the caller's stack offsets. The following call to `func_15049C40` takes the two output buffers. The production caller remains a placeholder. Full caller execution, hardware floating-point exceptions and gameplay remain unverified.
- Private and ordinary production Make builds produced the predicted ELF. All 1,454 other objects, 5,947 other named function bodies and 189,088 protected data bytes stayed fixed. The three adjacent quaternion helpers and data pools were unchanged.
- Production ELF SHA-256 is `03bbd4b4ab19910b860ffcd6db202c1b29bec7ee2055473ee63525b7bc01cb7a`. Private archive `quat-qualified.zip` has SHA-256 `7846eb984b5e93706602ea6b5a4331cd9df991f9b63375fb5ecc23f830a905a3`.

## Handoff

The production recount gives 5,169 / 5,527 total (93.52%) and 4,496 / 4,854 Game (92.62%). Init and Debugger remain exact with zero address drift. Another 82 matches reach 5,251.

Inspect `func_15129934` next. Keep `func_1512DEA4` open. The word copied at `0x151297DC` supplies its kind through `func_1512DD50`. The producer copies the low byte without restricting it to 0 through 3. The earlier consumer tests failed all 16 out-of-range cases.
