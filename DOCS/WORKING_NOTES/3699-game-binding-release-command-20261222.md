# Binding release command - 2026-12-22

## Game slice 1E73B0

func_15149434 selects func_151BE0AC through D_8008A8D8 index 51 at 0x8008A9A4. For command 0x3B the callback releases the effect if the incoming value matches the binding at offset 0x28 or if the tag bytes match. If neither matches it returns without forwarding. All other commands go to func_15169850. A branch-local byte pointer preserves the second source load.

IDO emits all 35 instructions with two relocations and no guard. Guest tests entered through the dispatcher for 8,192 cases with a controlled release call and the linked forwarding helper. The native harness checked every command against 256 value and tag combinations at two optimization levels, totaling 131,072 calls and 12 rejected mutations.

All 1,475 production object hashes, the ELF, map, guard CSV and 189,088 protected bytes stayed unchanged. Six existing pointer and integer warnings remain in neighboring wrappers. The prior binding-state regression initially expected the pre-conversion symbol size in candidate mode. It passed in production mode with the installed source and object checked directly.

All 5,636 converted functions matched with zero address drift. Of these, 3,930 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
