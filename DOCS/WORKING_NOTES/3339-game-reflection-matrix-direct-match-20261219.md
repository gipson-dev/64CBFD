# Note 3339 - Reflection matrix

This completes the recovery in [Note 783](783-game-reflection-look-at-matrix-semantic-recovery-20261003.md). The four final-column assignments determine IDO's register allocation. Keep their literals explicitly single precision.

| Final column | Body words | Frame bytes | Words matching at retail offsets |
| --- | ---: | ---: | ---: |
| Integer zeros and one | 282 | 120 | 43 |
| Float zeros and integer one | 285 | 104 | 258 |
| Integer zeros and float one | 282 | 120 | 43 |
| Float zeros and float one | 288 | 104 | 288 |

The compiler output and padded object have identical body bytes and one R_MIPS_26 relocation at +0x2C to guMtxIdentF. Seven helper placements passed. No new patches, compiler options or assembly changes.

## Verification

The MIPS harness exercised 4,096 inputs against both retail and the independently linked candidate. Each input went through the float routine and the fixed-point wrapper `func_15047B80`, with original guMtxIdentF and guMtxF2L instructions verified against the candidate ELF. Cases included 512 coincident eye/target pairs, 512 zero up vectors, 1,024 parallel or antiparallel vectors and 2,048 randomized inputs. The harness checked the call sequence, stack restoration, matrix, reflection records and adjacent sentinel bytes.

Native 32-bit O0 and O2 each reproduced 393,216 bytes of float matrices and LookAt records after endian conversion. The controls changed each fallback axis and a color byte. All four diverged. These are numerical and object checks. No gameplay session was run.

The independent prediction changed only the function slot and symbol size from 1,128 to 1,152 bytes. Both Make builds produced ELF SHA-256 `bd12bf706bfda91e234c4048eda031c290d31b0d97124ac899858afb2cc94f81`. All 1,454 other objects, 5,947 unrelated functions and 189,088 protected bytes stayed fixed. Repeat dry run planned zero compiles.

Total 5,301 / 5,526 (95.93%). Game 4,628 / 4,853 (95.36%). Zero address drift.
