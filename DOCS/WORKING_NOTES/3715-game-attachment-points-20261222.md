# Attachment points - 2026-12-22

func_150D4AE0 prepares two points for func_150D3360 and func_150D3A68. When the actor has transform data, it passes D_800A09D0 and D_800A09DC to func_1514654C with the two output pointers. A nonzero helper result becomes 1. Failure returns 0. Only an actor without transform data gets the fallback points at its own X and Z and at Y + 100 and (Y + 100) + 500. That path returns 2.

All 61 words and five relocation bindings match directly without guards. The MIPS harness ran 4,096 calls at 0x150D3404 and 0x150D3AEC with a controlled transform helper. It checked the argument arrays, fallback positions, return codes and saved registers. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations. The neighboring cleanup routines also passed with the newly compiled object.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,658 converted functions matched with zero address drift. Of these, 3,952 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
