# EEPROM timers match without guards - 2026-12-24

The [request](1893-eeprom-request-timer-match-20261031.md) takes a byte address. Updating its definition and declaration in game_33990.c recovers the byte load from SP+47 at +0x3C. All three call sites already supply byte values. Their object stayed identical across the normal and no-unroll build steps.

The request and [poller](2375-game-eeprom-write-poller-match-20261113.md) read the low word of the 64-bit clock at D_8002BD10 + 4. The linker places it at D_8002BD14. Removing the four alias guards lets the compiler use the clock symbol directly. The 64-bit multiplication and division are unchanged.

## Verification

Run `python3 -B scripts/verify-eeprom-timers.py` with the local US image, ELF and 32-bit SDK test environment.

- The request matched 58 instructions and the poller matched 87 plus three alignment words. The three direct calls at ROM 0x344F0, 0x348D4 and 0x34AD8 matched.
- Guest tests exercised 1,296 request cases and 2,880 poller cases per stream. Each native profile at O0, O2 and O3 passed 65,536 request and 1,280 poller cases. Twelve request controls and eight poller controls were detected. The tests model EEPROM services. They do not exercise physical storage or player saves.
- The private link predicted the original ELF exactly. Production matched the private EEPROM object. Its only text differences from the previous padded object were two low-word addends at +0x6C and +0x1C0. Four relocations changed symbol, with corresponding symbol and string table changes. All 1,474 other objects, the ELF, map, extracted binary, progress files and 189,088 protected Game data bytes were unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,158 word guards across 1,678 functions and 4,237 guard-free functions (71.63% of 5,915).

## Other screening

For func_1513B798, changing the completion flag to a byte changed allocation and did not restore both retail spill instructions. Its guards remain.
