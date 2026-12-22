# Trail wave sampler - 2026-12-22

## Game slice 117490

func_15134E48 selects func_150EA490 through slot 2 of D_80089B5C at 0x80089B64. The callback reads the wave state at trail offset 0x80. It takes bits 16 through 23 of the current phase, subtracts a quarter turn and calls func_151423D8. It scales the cosine by amplitude and adds the base. Only then does it advance the phase by the step times D_800BE9E4, wrapping at 32 bits.

The compiler emitted all 28 words directly with three relocations and no guard. The padded object preserved D_800A1460. The guest test ran 8,192 cases through the linked dispatcher and cosine helper across all 256 angles. Two 32-bit native builds checked 131,072 calls with an instrumented angle helper and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,632 converted functions matched with zero address drift. Of these, 3,926 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
