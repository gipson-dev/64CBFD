# Enabled record tag query directly from C

[Note 1537](1537-enabled-record-tag-query-byte-match-20261018.md) documented the guarded match for func_15022B08. The native alias is hasEnabledRecordTag.

A single index now selects the enable halfword and the eight-byte descriptor. Short-circuit evaluation skips the tag comparison for disabled entries. The query compares descriptor byte 2 against byte 0x72 of the selected 0xA0-byte record and stops on the first enabled match.

The default no-unroll profile emits all 39 words and eight relocation sites without the nine guards. The other 56 functions kept their bytes and relocation sites under both compiler profiles. The guest suite reached 38 words. The unreachable increment at offset 0x80 was checked by value.

Run `python3 -B scripts/verify-game-enabled-record-tag.py` under WSL. It checks the current compiler output, fitted object, ELF and retail. The query passed 2,688 guest cases, 20 count and pointer lifetime cases and 472 read-prefix comparisons. The caller at 0x1511A738 passed 162 cases. Another 48 checks cover only two retail caller windows. Native32 with UBSan passed 16,384 cases at each of -O2 and -O0. Seven deliberately incorrect versions failed at -O2. No live gameplay or hardware test was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,031 guard rows remain across 1,178 functions, including 1,120 Game, 57 Init and one Debugger function.
