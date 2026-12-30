# Game text window tick

[func_1516AA70](../../conker/src/game/translation_units/text_window_tick.c#L43)
updates the text window state machine. The function pointer at US ROM
offset 0x230FDC still targets the same entry.

## Compiler scheduling

A separate compilation unit places the 32-entry switch table at offset
zero in its own literal pool. The existing literal binder places it at
jtbl_800A6CD8 without disturbing the anchor scale constant D_800A6DBC.
The explicit exit in case 32 keeps the state store before the branch
and restores its delay slot and 16 earlier branch displacements.
Copying the first fade component to the other two separately recovers
the temporary register used by retail.

IDO emits all 787 instructions with an 80-byte frame. The check covers
44 relocations and all 32 switch destinations. Both owner profiles
preserved code and relocations for the other 11 functions.

## Verification

The [tick test](../../tools/tests/test_game_text_window_tick_1516aa70.py)
compares raw output, fitted code and linked bytes. Guest replay covered
669 instructions and 3,322 helper calls across 2,048 cases. Native replay
passed 1,024 cases each at -O0 and -O2 and rejected three negative controls.
All seven tick, anchor, constructor and command text tests passed.

Focused Make preserved 1,474 of 1,475 object hashes. Only the owner's
symbol, string and relocation tables changed order. All 105 symbols and
275 relocations agreed after resolving indices. The private and production
links preserved the baseline ELF. The map, binary and progress CSV were
unchanged. All 5,919 converted functions matched with zero address drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
