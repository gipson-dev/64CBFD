# Effect expiration - 2026-12-22

func_151C229C and func_151C2734 call func_151C455C at 0x151C26F0 and 0x151C27BC. It subtracts elapsed time and returns 1 while the timer remains positive. On expiry it optionally reports the position and linked record index to D_800E0940, then reads the flags and signed callback selector again before dispatching through D_8008FBD0. Selector -1 skips that call. The function returns 0 after expiration.

All 58 words match directly with six relocation bindings and no guard. The slice retains the existing D_800AAA7C read-only data binding. The MIPS harness ran 5,376 cases from the two linked call sites using controlled callback bodies. It checked the return value, timer, callback order and arguments, including changes made by the first callback to the second callback's flag and selector. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,656 converted functions matched with zero address drift. Of these, 3,950 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
