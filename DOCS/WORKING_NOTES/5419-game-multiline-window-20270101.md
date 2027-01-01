# Multiline window text

[drawMultilineWindowText](../../conker/src/game/generated_197C20.c#L349)
(func_1516C934) calculates the window origin before scanning the text.
The primary IDO profile now uses -Wab,-nosymregs. The window and tick
profiles retain their original options. The setup changes nine raw words
at +0x58 through +0x78. Both subtractions at +0x74 and +0x78 now match
directly. The other seven changed sites remain guarded. All ten neighboring
functions, the 288-byte frame, 12 bindings and data sections are unchanged.

## Verification

- [The multiline tests](../../tools/tests/test_game_multiline_window.py)
  check the selected profile and each of the 58 remaining rows. The
  retail and raw guest traces agreed across 144 cases covering all 201
  instructions. The caller and linked slot match the US image.
- The same 144 cases passed under SDK32 at -O0, -O2 and -O3.
  All five deliberate errors were detected. The fixture models drawing
  calls and does not establish visual output.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5431-private.
