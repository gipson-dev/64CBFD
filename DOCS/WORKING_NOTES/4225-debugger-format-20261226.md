# Debugger format parser

Debugger `formatDebuggerText` (`func_16001BB4`) emits all 402 words and 14 relocations directly. This retires the 14 guard rows from the [original linked match](006-debugger-printf-byte-match-20260925.md). The symbol remains 1,608 bytes with a 224-byte frame.

The character loaded at the start of each scan belongs to that iteration. Declaring it there restores the loop preload and branch schedule. The five padding sites use individual remaining counts and chunk sizes. The first chunk variable precedes the scratch buffer, keeping the buffer at SP+0x7C. The unused pad local is gone. Format advancement and the callback ABI are unchanged.

## Verification

- `scripts/verify-debugger-format.py` checks raw IDO instructions and relocations. It compares the complete Debugger and Init sections and runs both images through `func_16001B34`, the variadic caller. The integer conversions use the actual 64-bit division helpers in MIPS64 mode.
- Each image passed 407 cases covering literals, escaped percent, integers, strings, floating point, the count conversion, signed widths from -65 to 65, precision and six output failure positions. Retail includes the trailing NUL in the last literal run and its count. The wrapper appends another NUL. Failure returns only the successfully emitted count.
- The SDK32 parser harness supplies a bounded character converter. Each of -O0, -O2 and -O3 passed 137 cases. Negative controls caught changes to chunk size, left alignment and output accounting. These checks do not exercise a live crash display.
- All 1,475 production object hashes, ELF, map, binary and progress rows were unchanged. All 5,919 linked C functions match and the inventory retains 132 assembly slots. The independently reproduced 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Direct matches total 4,576 of 5,919 (77.31%). Debugger has 174 of 181 (96.13%). The 1,343 remaining guarded functions use 93,603 rows.

## Remaining Debugger guards

| Function | Guard rows |
| --- | ---: |
| `func_16001390` | 2 |
| `func_16000F8C` | 5 |
| `func_160014F0` | 21 |
| `func_1600078C` | 25 |
| `func_16000590` | 53 |
| `func_16001044` | 119 |
| `func_16000B14` | 201 |
| **Total** | **426** |
