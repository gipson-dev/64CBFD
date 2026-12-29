# Game flare list - 2026-12-28

[renderProjectedFlareList](../../conker/src/game/generated_1AB530.c#L103)
(func_1517E28C) now emits all 135 words with 127 direct matches and
all 21 relocation offsets and targets intact. This reduces the 43 guard
rows from [Note 2594](2594-game-list-render-guarded-byte-match-20261120.md)
to eight. No insertion or omission remains.

The projection path stores the result in the strength local and checks
for exactly one before selecting the brightness. The depth path reloads
the flags in each branch because the helper can modify them. The raw
function grew by three words. Four later functions moved by 12 bytes
in the compiler object. All seven neighbors kept their bodies and
relative bindings, and fitting restored every original address.

The eight remaining edits cover the two branches following projection.
IDO uses branch-likely delay slots for the sample and flags loads. Retail
sets strength in the first delay slot and reads flags on both exits.
The paths converge on the intensity test with the same data.

## Verification

The [verifier](../../scripts/verify-flare-list.py) checks the branch
instructions, guard metadata, fitted body and direct caller at ROM
offset 0x46FD0. Raw and retail streams passed 1,024 guest cases with
identical final memory and 134 words visited in each. Native tests
passed 745 cases at each of O0, O2 and O3 and rejected three mutations.
Native cases require a defined first depth sample. The guest suite
also exercises retained stack contents. The separate flare sprite
verifier passed again, including the 361-word direct match.
Helpers are modeled in the list tests. No live rendering was tested.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 850 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
