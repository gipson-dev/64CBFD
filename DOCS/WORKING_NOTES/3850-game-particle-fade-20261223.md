# Particle fade and generated_1CC440 completion - 2026-12-23

func_151A26EC was the final assembly routine in this unit. All 39 functions now have C definitions and 16 have no matching guards. Make compiles this unit directly. The reference assembly remains available.

The five direct calls are in func_150E03F8, func_151A2C24, func_151A7610, func_151B86F4 and func_151BC370. No aligned pointer literals were found. The five translation units now agree on three vertex pointers, three floats and the widths and signedness of the eleven remaining parameters. The old full-word declarations obscured the signed halfword and byte loads. The function returns zero on both allocation paths, including when its result is forwarded by func_151BC370.

Both fade durations are clamped to at least one before signed division. A successful allocation copies two overlapping eight-byte windows into adjacent payload slots at 0xA8 and 0xB0. The final byte is unspecified padding. The two random flag draws remain sequenced.

## Compiler comparison

Assigning both fade steps before the payload limit and mode and spelling out the render bits recovered the register allocation. IDO emitted all 157 instructions, five relocation bindings and a 168-byte frame. The private padded objects matched across all five units. No guards changed.

## Checks

Retail, raw relocated and padded MIPS each passed 1,440 cases through the five real JALs and delay slots with synthetic inputs. The harness intercepted random draws, allocation and copy. It checked duration extremes, descriptor fields, payload offsets and bytes with a known stack fill, stack restoration and return value. Native 32-bit tests passed 512 cases at each of -O0 and -O2 with undefined-behavior traps. Both rejected changes to the division numerator, mode, copy destination and callback. No gameplay test was run.

Production Make rebuilt the five units using six compiler invocations. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,799 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 252 assembly functions occupy 211,040 bytes, including 115 frames for further caller and ABI review.
