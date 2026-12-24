# State flag selector matches without guards - 2026-12-24

The [world impact switch](3883-game-trace-impact-20261223.md) now follows the [state selector](335-game-state-flag-selector-match-20260927.md) in generated_AEB40.c. The compiler places the [spawn gate](3294-game-spawn-gate-match-20261218.md) constants at offsets 0 through 12 and the 69-entry selector table at +0x10. The existing D_8009CC30 mapping resolves all five loads directly. The selector matches all 27 instructions with no guards. The spawn gate retains 21 scheduling guards.

The impact table moves to +0x124. Its existing guard at +0x70 checks the new input offset and still targets jtbl_8009CBE4_game. No new guards were added. Comparing all 31 functions by symbol found only six changed load offsets and identical function-relative relocations. All 116 table entries retained their original function-relative destinations across the three switches. The padded object was byte-identical.

## Verification

Run `python3 -B scripts/verify-state-selector.py` with the local US image, ELF, Unicorn and 32-bit toolchain.

- The script checks the four constants and all 69 relocated selector entries against linked Game data. It compares the linked selector, spawn gate, impact and setup functions against retail.
- The guest tests ran 666 cases directly and through the original call sites at 0x1508304C and 0x150A1294. The 1,998 runs checked the full actor buffer and both caller delay slots, including null and disabled attachments and out-of-range states.
- Native checks ran all 666 cases at O0, O2 and O3. They detected a changed switch case, an incorrect bit mask and an inverted attachment test. No hardware or gameplay test was run.
- Make rebuilt generated_AEB40.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,207 word guards across 1,690 functions and 4,225 guard-free functions (71.43% of 5,915).
