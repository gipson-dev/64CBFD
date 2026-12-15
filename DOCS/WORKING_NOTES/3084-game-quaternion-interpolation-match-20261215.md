# 3084. Quaternion interpolation

15 December 2026

## Result

[generated_770F0.c](../../conker/src/game/generated_770F0.c) replaces the zero-return placeholder for `func_15049EDC` with a four-component quaternion blend. The US slot is `0x15049EDC` through `0x1504A13F`. IDO 5.3 emits all 153 words directly from C with the existing optimization profile, 48-byte frame and eight relocations. No new guard rows or alignment words are involved.

## Interface and behavior

The single direct retail caller is `func_15038620` at `0x150397DC`. After the sign adjustment in `func_15049C40`, it passes pointers at stack offsets `0xB8` and `0xA8`, a float through `a2` from `0xF8`, and a destination at `0x98`. The next call passes the destination to `func_1504A140` for matrix construction. The caller remains unmatched and receives no credit.

The routine compares the dot product with the [two retail constants](../../conker/asm/data/23DB50.rodata.s) at `0x80099094` and `0x80099098`.

- Below `0xBF7FFF58` (about −0.99999), subtract the weighted second quaternion from the weighted first.
- Between the limits, including equality at either end, compute the angle with `func_15048360` and call `sinf` on the angle, the first fraction and the second fraction. Divide each fractional sine by the original sine.
- Above `0x3F7FFF58` (about 0.99999), add the weighted components linearly. Retail neither clamps the factor nor renormalizes the result.

Scoping the five angle and weight temporaries to the middle branch recovered the early return schedule. Their declaration order recovered the spill slots. The dot product and the angle share one local. The two providers match their complete retail slots.

## Verification

[The focused tests](../../tools/tests/test_game_quaternion_interpolation.py) compare compact and padded code with the US binary and run 216 guest/native cases. They cover the limits and adjacent representable floats, in-range and extrapolated factors, distinct output, and writes over either input. The instruction model uses single-precision arithmetic and controlled angle and sine results. Native code checks helper arguments and order against the guest trace, so this isolates the blend from the providers' approximation algorithms.

The cases reached 152 instruction positions. Zero-based word 122 is the duplicate transfer after an unconditional exit. The branch-likely at 60 executes its copy at 61 when taken and lands at 123. The other path exits at 120. The test verifies both branch encodings, the duplicate and the complete reachable set. The byte comparison includes word 122.

- All 74 focused tests passed in both the isolated and installed trees. Fifteen behavior mutations failed as expected. The shared tools audit checked 11,354 unchanged files and preserved the separate dirty tools checkout.
- Both padders matched. Fifteen GNU links across five placements agreed, including signed low-half carry boundaries. All three neighbors and all 1,454 other objects stayed fixed.
- The private and ordinary production builds matched the independent full-image prediction with zero exclusions. There were 458 changed code bytes and 65 metadata bytes, totaling 523 bytes. The function size grew from 12 to 612 bytes. Five symbol entries changed order without changing their addresses or values. Symbol and string table changes accounted for 26 and 39 bytes respectively.
- The other 5,947 named functions and 189,088 protected bytes remained fixed. Seven predictor mutation checks passed. The subsequent dry run requested zero compiles.

ELF SHA-256 `a810fb3de54df2a50d7a57ab2aa3fb4e55592b4c3cb95eee7aaa6e600936f2d8`

Private evidence archive SHA-256 `24afe31035b8b6cf0438182e320155241a353180f2ac40a1a947a9dec2d2bd3b`

## Status and next check

Total **5,046 / 5,527 (91.30%)**, Game **4,373 / 4,854 (90.09%)**, Init 492 / 492, Debugger 181 / 181. There are 481 remaining differences and zero address drift. Another 205 matches reach the 5,251 threshold.

The sampled PC generated file still has empty bodies for the blend, caller, angle helper and matrix writer. Active host provenance was unverified. No host files, Release artifacts or saves changed. Runtime and hardware behavior remain untested.

Next inspect `func_1516D738` in `generated_19A8B0.c`, a 153-word slot with three direct calls. It has no new credit.
