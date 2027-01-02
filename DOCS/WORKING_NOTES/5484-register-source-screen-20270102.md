# Register allocation and branch operand trials

At 99a0ce8c6 the unmodified IDO controls reproduced the guarded words listed below. Private batches compiled renamed variants with the owner compiler options and compared instructions and relocations against the control with the ledger applied. The Init control used the source before assembly processing. These are screening results only. A positive result would still require a standalone owner rebuild and independent retail verification.

| Function | Guard offsets (hex) | Variants | Best differences | Source changes screened |
| --- | --- | ---: | ---: | --- |
| func_15111858 | 58, 60, 68 | 153 | 7 | Allocation result ownership, loop initialization and store ordering |
| func_1000B3D4 | 2C, 38, 40 | 192 | 3 | Parent qualifiers, casts, null tests and block boundary |
| func_1000B3D4 | 2C, 38, 40 | 64 | 3 | Assignment in condition and child load boundary |
| func_151B70B4 | 18, 20 | 288 | 7 | Load current first, vary copy expression, signedness and first comparison |
| func_15195868 | 44, 64 | 576 | 2 | Reverse texture opcode comparison, cast operands, test equality via XOR or subtraction |

The controls for the allocation and endpoint routines already have fewer differences than any of their trials. Retain the existing source. For the texture scan, try changing how the initial and repeated opcode reads share the loop condition before varying comparison syntax again. For Init, the target loads the stack argument into t6 instead of v1. Changing parent assignment placement alone has also failed in [Note 5479](5479-init-and-resource-register-trials-20270102.md).

No production source, guard, assembly or progress count changed. No new link or ROM identity claim follows from these trials.
