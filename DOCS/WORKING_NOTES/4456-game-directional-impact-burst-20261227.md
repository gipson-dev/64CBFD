# Directional impact burst

[emitDirectionalImpactBurst](../../conker/src/game/translation_units/impact_burst.c#L21) (func_15136F50) now emits all 432 instructions directly. The impact dispatcher passes kind 1 at 0x151377F8 and kind 0 at 0x15137824. A failed basis exits immediately. A degenerate basis retains the main burst and particles while omitting scatter and marks.

Keeping the surface buffer address as a pointer until the integer argument to func_151D9B8C restores the four setup instructions at +0x4B4. A dedicated translation unit emits six floats in retail order at D_800A4634. The Make pool check verifies all six values, twelve relocations and their addends. This removes sixteen guards.

Splitting the pool shifts sixteen expected LO16 offsets by 24 bytes across func_15139D74, func_1513A6E0, func_1513ABB8 and func_1513B0F8. All replacement words are unchanged. All 64 neighboring functions retained their fitted instructions and relocations. The production ELF matched the private prediction. Relative to the previous ELF, 40 metadata bytes changed as two of 20,292 symbol entries reordered. The complete symbol set and all bytes outside the symbol and string tables matched. The production map and binary were unchanged.

[Verification](../../scripts/verify-directional-impact-burst.py) checks both call sites, the linked slot and the original literal bytes. The 120 MIPS cases check helper order, including random draws, and surface pointer forwarding. SDK32 passed 120 cases each at -O0, -O2 and -O3 and detected changes to the distance boundary, basis gate and forwarded pointer at each level. The actor switch verifier passed 4,096 dispatches per profile. Helpers were modeled. No gameplay or hardware test ran. The existing native zero initialization for unwritten basis axes remains in place.

The 1,475-object audit found only the intended owner change. Existing Make recipe warnings and unrelated IDO pointer warnings remain. All 5,919 linked C functions match without drift. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The 88,813 guard rows cover 1,046 Game, 57 Init and one Debugger function. Assembly remains at 84 Game, 47 Init and one Debugger slot.
