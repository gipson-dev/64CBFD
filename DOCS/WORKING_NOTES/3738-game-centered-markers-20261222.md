# Centered markers - 2026-12-22

Two branches of [the actor effect dispatcher](2956-game-actor-effect-dispatcher-match-20261209.md) now call typed C implementations in generated_1F4650.c. Both routines use the descriptor and state types from func_151CAD28. The fields at 0x1B through 0x1D now have color names because their values vary across all three builders.

| Builder | JAL from func_151C9BA0 | Words | Frame | Relocations |
| --- | --- | ---: | ---: | ---: |
| func_151CAB78 | 0x151C9DCC | 108 | 232 | 4 |
| func_151CCD1C | 0x151C9D50 | 94 | 224 | 2 |

Command 9 and the default branch request resource 100 with callback 0. A nonzero alternate argument selects callback 4. The marker spans 12 units per side, doubled when D_80082FA0 is positive. The second builder takes three color bytes and selects resource 180 at 65 units per side. Command 27 passes (255, 0, 0) when D_800BE9F0 differs from 0x27 and D_80082FA0 is nonzero.

Both builders use the player slot at owner offset 0x23D for the descriptor and flag bit 11 plus the slot. The C shift assumes a valid player slot. Both call func_1515548C with 88 extra bytes and copy the state to offset 0x70 only after successful allocation. Unassigned descriptor and state bytes retain their stack contents.

The 960 MIPS cases exercised the linked dispatcher and direct entries with the linked sprite creator, controlled reset, allocation, copy and follow-up calls. They checked all four player slots, both allocation outcomes, the complete 200-byte result and adjacent canaries. The 32-bit native harness called each builder 65,536 times at each of -O0 and -O2 and rejected eight mutations at both settings. Both builders matched directly from IDO without new guards.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,682 converted functions matched with zero address drift. Of these, 3,976 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
