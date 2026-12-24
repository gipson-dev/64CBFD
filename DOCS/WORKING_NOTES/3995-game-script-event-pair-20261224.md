# Script command 39 event pair matches directly - 2026-12-24

The two-byte dispatcher `func_150F9720` in `generated_124920.c` now emits all 26 retail words. This removes the 11 frame corrections from [Note 380](380-game-dual-event-byte-dispatch-match-20260928.md).

The caller `func_1509D780` passes script byte 7 in the delay slot of the call at 0x1509D7C0. The dispatcher initializes a word and a code byte at sp+0x20, then passes the same record to `func_151494E0` twice with selector 0x42. Typed fields replace the old s64 buffer. Indexing the pair directly lets IDO preserve the table pointer in the retail 40-byte frame. The first receiver can change the record or the next table byte, so only initialize the word once and read the second code after the first call.

The receiver takes an s32 address and a u8 selector. The declaration also covers `func_150F884C`, which now explicitly passes the N64 address of its selector-0x3F payload. All 12 instructions of that neighbor remain exact.

## Verification

Run `python3 -B scripts/verify-script-event-pair.py` in the US build environment with Unicorn.

- The verifier binds five relocations in a fresh IDO object and compares all 38 instructions across the two functions against the US image. Both functions have zero word guards.
- The 1,024 guest cases execute the original command-39 call and delay slot, then the recovered dispatcher. A stub clobbers caller-saved registers and optionally mutates the first event and next table byte. The tests check the shared record address, unchanged padding, second read and stack restoration. A synthetic table exercises all 256 index values without assuming the retail table has that many entries.
- Each of -O0, -O2 and -O3 passed 256 native 32-bit UBSan cases through both functions. The tests cover the receiver interface, not full gameplay.
- Private comparison preserved symbols and relocations. The complete 17-function padded object matched production. Make rebuilt one owner and preserved all 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes. The follow-up dry run was current.
- The inventory verified 541 original slots with 136 remaining in assembly. All 5,915 linked C functions match. The full 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,720 word guards across 1,791 functions and 4,124 guard-free functions.
