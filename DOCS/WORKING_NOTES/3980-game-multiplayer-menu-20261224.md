# Multiplayer menu rendering - 2026-12-24

Converted `func_151EC648` in `conker/src/game/generated_215960.c`. The only direct call is at 0x151EC478 in func_151EC3E8 after a display list submission when the panel state at +0x3E is one. The inventory found no aligned Game data pointers into this slot.

The renderer returns the advanced Gfx cursor. It remembers the last heading during transitions, draws the front of the five-option carousel in mode zero, delegates the results screen in mode three, and draws two or four player slots in mode four. Preview creation and removal use the fade value before the frame update. The suggestion helper func_151E24F0 requires a count below three to return any entries.

## Verification

- Run `python3 -B scripts/verify-151ec648-menu.py` with IDO and Unicorn. All 1,024 paired tests passed before applying guards, half through the original HUD dispatcher. Retail trigonometry ran with controlled roster, preview, text and sprite helpers. Checks cover call arguments, resource descriptors, display-list memory, cursor, fades and preview pointers. These tests do not establish visual acceptance.
- The private 32-bit native tests at -O0 and -O2 exercised slot joins, removal, fading and results dispatch. Both builds rejected mutations to slot spacing and fade direction.
- Raw IDO produced 669 words in a 280-byte frame with 98 relocations. Retail uses 661 words. The 271 guards cover heading reloads, loop and spill allocation, scheduling and a hoisted icon address. Fourteen omissions and six insertions restore the retail length. All 18 JAL relocations align with the same helpers. This is a candidate for future guard reduction.
- Production Make rebuilt one owner. All 1,475 object hashes, ELF, map, binary and 189,088 protected data bytes were unchanged. All 5,910 converted functions match after linking. The guard table contains 96,369 rows and 4,111 C functions remain guard-free.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The audit covers all 541 original slots. The remaining 141 assembly routines occupy 88,804 bytes.

Five frames remain for ABI review. Check func_151C0698 next, starting with callers func_15070144 and func_15070300. No host-port source changes.
