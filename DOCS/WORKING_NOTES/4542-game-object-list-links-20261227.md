# Game object list links

[prependObjectToList](../../conker/src/game_1944C0.c#L806) now produces all 20 words directly. Storing the previous head into the next link before testing that link lets IDO use t0 across the load, branch and stores. This removes the four register guards from [Note 155](155-game-row-list-head-insert-match-20260926.md).

Insertion and removal share a 104-pointer ListRow type. The update walkers use the first 101 columns. The render walker visits all 104. The corrected comment describes these loop bounds without assuming the last three columns lack descriptors.

| Function | Name | Words | Relocations |
| --- | --- | ---: | ---: |
| func_15168A2C | moveObjectToDefaultList | 8 | 1 |
| func_15168A4C | prependObjectToList | 20 | 2 |
| func_15168A9C | unlinkObjectFromList | 29 | 2 |
| func_15168B10 | moveObjectToColumn | 13 | 2 |

Only insertion adds a compiler-only match. The other three routines already matched. Unlink now agrees with the void pointer declaration in generated_15F680.c. The move wrapper keeps the 32-bit address interface in functions.h. Direct insertion calls occur at 0x15167AB0 and 0x15168B2C.

## Verification

- The [regression](../../scripts/verify-object-list-links.py) compares unpatched compiler bytes and relocations to the installed object and the bound instructions to the ELF and retail ROM.
- MIPS execution connected all four routines for 208 sequences across both rows and all columns. It compared the full table and four nodes after each of seven operations, including a middle-node transfer and a move to column zero.
- Native 32-bit tests at -O0 and -O2 with undefined behavior checks passed 208 sequences each. They also exercised tail removal and draining every list. These tests use valid nodes and indices. Gameplay and hardware were not tested.

Focused Make preserved all 42 functions in the object, all 1,475 object hashes, ELF, map, binary and progress CSV. An existing allocator return conversion warning remains at game_1944C0.c line 391 along with duplicate Make recipe warnings. All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,138 guard rows remain across 980 Game, 57 Init and one Debugger function. Direct matches total 4,266 Game, 435 Init and 180 Debugger.
