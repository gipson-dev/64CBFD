# Entry fade and phase - 2026-12-22

func_151670C0 dispatches the update at descriptor 60 (0x8008C0D8). The constructor func_151D26C0 sets state to 1 and func_151D2718 changes matching IDs to -2. The callback advances the signed counter by the global tick count times state. Positive motion above 236 fades toward zero at 296. The other path doubles the counter. The result is capped at 128, the phase advances by one and wraps at 256, and counters outside 0 through 300 request removal through func_1516972C.

The unsigned shift preserves the low halfword of the descending ramp even when the difference is negative. All 53 words match directly with three relocation bindings and no guard. The MIPS harness ran 2,048 cases through the linked list dispatcher, comparing all 24 entry bytes and intercepting removal requests. Native tests covered every 16-bit starting counter at two optimization levels for 131,072 calls and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,648 converted functions matched with zero address drift. Of these, 3,942 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
