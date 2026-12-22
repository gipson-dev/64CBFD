# Calls inside Game assembly slots - 2026-12-22

At 767b3444, 27 Game JAL instructions target five addresses inside three of the 325 remaining Game assembly slots. The [caller table](3735-game-interior-calls.tsv) lists each address and the object supplying its code. Keep the [original inventory](3626-assembly-ef2126c6.tsv) frozen. Its rows measure progress extents, which can include several callable routines.

## Split the vector helpers for review

The 240 bytes assigned to func_150AD8B0 span three linked objects. Preserve all three until each replacement has been checked independently.

| Entry | Linked object | Bytes including alignment | Game JALs | Decision |
| --- | --- | ---: | ---: | --- |
| 150AD8B0 | generated_DAD60.c.o | 80 | 5 | Keep the 19-word cross product and one alignment word. The y store occupies the return delay slot. |
| 150AD900 | DADB0.s.o | 48 | 7 | Dot product. Review with the following entry as one object. |
| 150AD930 | DADB0.s.o | 48 | 6 | Vector length. The square root occupies the return delay slot, followed by alignment. |
| 150AD960 | DAE10.s.o | 64 | 6 | Retain the signed distance approximation with trapping arithmetic and a shared exit at 150AD990. |

The link map assigns absolute names to the last three addresses. Check the contributing text objects as well as the symbols. Replacing the cross product alone would leave 160 bytes of assembly under the same progress row.

Private IDO 5.3 probes compiled the two f32 pointer helpers together using direct indexing and then three local components for the first vector. Both -O2 and -O3 produced 52 bytes for the dot product and 48 for length, with 112 bytes of aligned text against 96 retail. At -O3 the functions also reversed order. Keep DADB0 intact pending a direct schedule match. These trials do not establish provenance.

## Two other interior targets

- The call at 1510F808 enters func_150A49F4 after an earlier return in the func_150A44F0 extent. Preserve the branch from 150A3A78 into 150A4A94 when reviewing the table loads in D0F20.
- Seven calls enter func_150AA470 within D_150A9C40. D70F0 encodes the helper as words. It compares floating-point registers and assembles a six-bit result in v0. Keep this code with its private register interface when separating data.

## Adjacent assembly to preserve

- 150AD770 issues syscall 0. The three trailing zeros do not implement a normal return.
- 150AD780 adjusts f12 and falls through to 150AD78C. Both addresses have direct callers. Keep the two entries together.
- 150AD9A0 orders signed magnitudes with trapping subtraction and XOR swaps. The three routines at 150ADA20, 150ADA68 and 150ADACC share 64-bit state at 800885B0 and use MIPS III operations. Retain their existing assembly.
- 150ADAF0 saves its 0x48-byte frame pointer at 800D3858. Entry 150AE280 clears that global and branches to 150AE0AC with the saved sp restored in the delay slot. Both paths need the same epilogue.

## Verification

The complete linked .game section matched the extracted US image. Decode aligned opcode 3 words in that section and keep destinations strictly inside each remaining Game assembly interval. This excludes calls to the slot start, other overlays, indirect calls and branches. The counts measure static sites only. All 716 annotated words from 150AD770 through 150AE29F matched retail, as did all 541 frozen extents in the extracted image and linked ELF.

The independent US rebuild passed cmp across 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No source changes or guard removals are credited. All 5,678 converted entries remain exact and 373 assembly slots remain.
