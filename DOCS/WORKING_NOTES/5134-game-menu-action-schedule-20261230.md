# Menu action dispatch

[dispatchSelectedMenuAction](../../conker/src/game/generated_20AE20.c#L2277)
keeps a pointer to the action table across both lookups. The selector
can overlap the high byte of the button mask. Reading it again after
the mask store preserves the second lookup when that byte changes.
IDO folds the player-check label and emits 102 of 123 words directly.
The 32-byte frame and all 48 relocation bindings survive.

Run `python3 -B scripts/verify-menu-action-dispatch.py` after building.
The [verifier](../../scripts/verify-menu-action-dispatch.py) derives the
remaining register exchanges, two commutative additions and independent
setup order from the raw compiler output. It moves the corresponding
relocations with the instructions and checks all 21 guard rows, the US
slot at 0x212088, and direct and indirect calls at 0x151E553C and 0x151E5014.

The private replay adapted the [original harness](2838-game-menu-action-dispatch-match-20261202.md)
to the current array declaration and table pointer. The input tables matched
the linked ELF. It ran 5,120 cases over retail, raw IDO, the private padded
object and the prior production object. Every stream covered all 123 words.
The replay also checked 48 caller executions and 276 access boundaries
across retail and the two padded streams. Native 32-bit C passed 2,560
cases each at -O0, -O2 and -O3. All ten negative controls failed as
expected, including caching the selector across the button store.

Both compiler profiles preserved all neighboring functions. The current
Make recipe includes settings_menu and chapter_settings_save. The padded
object, 1,475 object hashes, ELF, map, binary and progress matched the
baseline. All 5,919 converted functions matched with no address drift.
The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
