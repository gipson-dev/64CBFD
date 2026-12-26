# Impact heading directly from C

[Note 3764](3764-game-impact-heading-20261222.md) established the original C behavior of `func_151D42E8` (`submitDirectedImpact`). The existing compiler output already matches all 72 instructions with six relocations and a 40-byte frame. Removed two guards that had converted numeric immediates into a reference to the absolute symbol `D_7FFFC000`. The C body and reference assembly are unchanged.

At +0x94 the conversion path loads 0x8000 into the upper half of the assembler temporary and ORs the result into the converted integer. At +0xBC the quarter-turn adjustment adds -0x4000 to t7. These instructions use separate register values. Neither needs an address. The raw, formerly guarded and new production objects each resolve to the same 288 retail bytes.

## Object and image audit

Only `generated_200930.c.o` changed among 1,475 production objects. Its .text changed at exactly two bytes, restoring the two immediate fields. The only other changed section was .rel.text, which lost those two HI16 and LO16 entries. All 250 surviving relocation records and 27 neighboring functions matched. The rebuilt object matched the independently staged object. The ELF, map, binary and progress CSV retained their baseline hashes. Existing duplicate recipe warnings remain.

Run `python3 -B scripts/verify-game-impact-heading.py`. It checks a fresh IDO compile, the two literals, the linked slot and both calls from `func_151C1654`. Emulation passed 2,052 cases for commands 0x24 and 0x25 including null directions and full-turn wrap. The native SDK32 test passed 65,538 cases at each of -O0, -O2 and -O3. A wrong turn offset failed at all three settings. The tests control the angle and intercept submission. No live gameplay was tested.

The assembly inventory retained 132 slots. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 92,164 guard rows across 1,169 Game, 59 Init and two Debugger routines.
