# Phase callbacks, timer and table lookup match directly in C - 2026-12-24

The callbacks use a shared byte-array view to index state beyond the owner header. The timer subtracts ticks with 32-bit wraparound and sets the index to 999 when the signed result is negative. The lookup returns 226.0f through the state field if the index has expired or the gate is not one. Otherwise it reads a float at offset four in a 0x44-byte table entry.

| Function | Role | Words | Guards removed |
| --- | --- | --- | --- |
| func_15108AB4 | Phase callback | 51 | 1 |
| func_15108B80 | Countdown | 16 | 7 |
| func_15108BC0 | Value lookup | 30 | 11 |
| func_15108C38 | Phase callback with mode update | 59 | 1 |

## Verification

Run `python3 -B scripts/verify-table-value.py` and `python3 -B scripts/verify-record-command.py`.

- All 156 relocated words match both the ELF and the retail image. The lookup's table pointer HI16 moves from +0x3C to +0x34. The other seven routines in the compact object retain their text and relative relocations, including the prior command handler that now shares the owner type.
- The original dispatcher and connected helpers passed 288 MIPS cases. Coverage includes negative offsets, expiry, subtraction wraparound, disabled tables, and both published mode values. Three 32-bit UBSan builds with strict aliasing disabled passed 196,608 native cases with identity stubs for the angle and sine helpers. The previous command suite passed all 9,224 MIPS and 2,359,296 native cases. No gameplay session was run.
- Make rebuilt generated_135D00.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,261 word guards across 1,708 functions and 4,207 guard-free functions (71.12% of 5,915).
