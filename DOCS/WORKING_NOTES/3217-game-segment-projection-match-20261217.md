# 3217 - Actor segment projection

`func_15130230` selects slot 23 of `D_80089670` at 0x800896CC and calls `func_150F6B00` at 0x1513025C. If either activation gate fails, the callback clears mask 0xC0001000. Otherwise it sets the mask, projects the actor position onto the reference segment, scales the result by 0.75 and clamps it to [0, 1].

The two script queries select a lateral coordinate of -900, 900 or 0. The callback sends three integers through `func_1509BFB0`. Retail truncates the longitudinal coordinate after adding the origin. The older commented draft converted the product too early and used floating-point variadic arguments.

## Match evidence

- IDO emits all 171 instructions directly from C with a 120-byte frame and no word patches. The next slot follows a single alignment word. The 25 relocations agree with assembly and five link layouts passed.
- The dispatcher and all eight helper targets match retail. The layout groups length at 0x150AD930 and dot product at 0x150AD900 under `func_150AD8B0`. Their individual entrypoints are defined in `conker/asm/DADB0.s`.
- 1,024 cases ran the original dispatcher and vector helpers with simulated script and heading services. Retail, compact, padded and linked runs agreed on calls and writes. Coverage reached 168 of 171 callback words. The remaining words at 0x150F6BFC, 0x150F6C1C and 0x150F6D84 follow unconditional branch delay slots and have no incoming branch.
- Native 32-bit C passed the same fixtures at -O0, -O2 and -O3. The harness detected six mutations. Gameplay and hardware remain untested.
- Private and production Make matched the independent prediction. All 1,455 objects were checked. All 5,947 other named functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `4f1ac7dba41247b6bc036bcedf898252ec71508075b5397c5d45f2d453df9b88`.

The recount gives 5,181 / 5,527 overall (93.74%) and 4,508 / 4,854 Game (92.87%). Another 70 matches reach 5,251.
