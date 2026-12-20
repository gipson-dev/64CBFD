# Actor dimension radius doubling - 2026-12-20

Tools `fbd2911f` doubles the existing radius in the state-dependent path of `func_1507C3E0`. This replaces the fixed 120.0f assignment in the [previous study](3474-game-dimension-publish-block-20261220.md). Retail words 148, 151 and 155 add the radius to itself. The five branches at 140, 144, 147, 150 and 153 now have the original primary opcodes and destinations.

The complete file matches 112 of 317 bound body words. Of the 49 retail branches, 40 agree in position, primary opcode and destination, up from 35. The draft retains 48 branches, the 160-byte frame, all 122 table entries and all six verified branches to word 289. Remaining differences include the water path, register allocation and the output epilogue.

Both checks from [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed. In addition to 8,192 differential cases, the guest test now checks each body against independently calculated results in 128 cases. It crosses state and camera presence, three trigger flags and four unsigned height increments including 0x8000 and 0xFFFF. The floats at sp+0x98 and sp+0x9C retain the full dimensions even when the published height wraps to 16 bits.

The O0 and O2 native harness runs each reproduced the 49,152 reference bytes. All four mutation controls were detected. The draft remains private with 205 differing words. No production count change.
