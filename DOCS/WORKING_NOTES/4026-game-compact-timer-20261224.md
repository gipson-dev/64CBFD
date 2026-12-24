# Compact timed callback matches directly in C - 2026-12-24

The compact timed callback `func_1515FFEC` now matches all 41 words after five normal relocations. Declaring the selector as a signed word before the unsigned byte flag and testing `!remove` makes IDO save and restore the flag at stack offset 0x1B with sb and lbu. The selector still comes from a signed byte. This removes the two corrections from [Note 741](741-game-compact-timed-callback-record-match-20261002.md).

## Verification

- Run `python3 -B scripts/verify-compact-timer.py`. The verifier compares raw relocated output against the ELF and retail image, checks the function pointer at ROM offset 0x2309F8 and runs 720 MIPS cases and eight native tests. The MIPS cases simulate the callback and release calls, including clobbered argument and flag registers. No direct Game JAL was found.
- The analogous `func_15158224` matched in isolation. Its owner failed the neighboring renderer's complete text check in `check_record_display_list_renderer_151582c8_pool.py`. Audit the complete raw object difference and renderer literals before changing that check. Its source and guards are unchanged. The environment color scan remains guarded as well.
- The private padded object matched production. Make rebuilt the affected unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,438 word guards across 1,749 functions and 4,166 guard-free functions (70.43% of 5,915).
