# Surface impact callback - 2026-12-22

func_15148BA4 dispatches through D_8008A450 slot 4 at 0x8008A460. The callback takes the current sample's X and Z from a 20-byte record and the contact height as Y. It submits the impact using the original order of the two scale multiplications, sets the payload state to 4 and returns 1.

Both callers of func_151D9FC0 pass a stack position pointer as the fifth argument. The helper now accepts that pointer directly, fixing two integer-to-pointer diagnostics at its downstream calls. The callback matches 52 words with one call relocation and no guard. The helper and all other object bytes were preserved.

The MIPS harness exercised 2,048 cases through the motion dispatcher and linked impact helper. It supplied a controlled surface query, checked the point and arguments, and intercepted the downstream submissions including the mode 2 and 5 exclusions. A native 32-bit harness ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,650 converted functions matched with zero address drift. Of these, 3,944 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
