# Game effect descriptor scheduling - 2026-12-28

[dispatchActorEffectDescriptor](../../conker/src/game/generated_1BA1D0.c#L404) (func_1518D1C0) now compares the row pointer against the end of the declared array. Two 0x1A0-byte steps consume exactly 0x340 bytes. The release callback can redirect the saved link, so traversal still reloads that link at the current depth after each release.

The bounded comparison eliminates the temporary register rotation described in [Note 3161](3161-game-effect-descriptor-dispatch-match-20261216.md). Guards fell from 156 to nine. Words 50 through 56 still need the retail row exit and branch-likely schedule. Word 65 changes only the table relocation and word 67 changes the table addend and relocation. After binding the table, 321 of 328 words match directly.

## Verification

- Tools revision 0437a825 checks all 18 destinations after the two 145-entry tables from [Note 4080](4080-game-preset-switches-20261224.md). Run `python3 -B -m unittest tools.tests.test_game_effect_descriptor_dispatch` with the built US ELF. The native harness now extracts the descriptor declarations and dispatcher independently of adjacent definitions.
- Passed 3,072 guest cases, nine negative controls, 480 comparisons across 15 caller windows, 144 allocator transfers and 2,016 native cases per profile at -O0 and -O2. These checks model callbacks and bounded caller windows. Gameplay was not tested.
- Both neighboring preset tests passed 15,072 cases combined. All 759 native aliases are distinct. Existing Make recipe warnings and a native return warning in func_1519E8F8 remain.
- Compared with 6f5a86014, all 60 other raw functions in the owner kept their bytes and relocations. Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match with zero drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
