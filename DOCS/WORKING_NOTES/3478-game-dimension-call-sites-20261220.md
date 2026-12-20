# Actor dimension call sites - 2026-12-20

Tools `159d58c1` scans the Game ROM region for direct calls to `func_1507C3E0`. The 13 call instructions and their delay slots match the production ELF. Each pair runs twice per implementation with controlled register and memory inputs, stopping at the return address. This checks the transfer into the function and its outputs, not every preceding caller instruction.

The delay slots at 0x1505CDCC and 0x151D4220 pass a null third output. The call at 0x1511A194 supplies sp+74 for that output. Its destination is prefilled with 0xFFFF before each execution.

All 156 words of `func_15044660` match the retail image. This second complete caller runs nine actor configurations at three vertical positions. It checks the three output addresses, stack restoration and two derived floats at 0x800CBDD8. The [list walker](3477-game-dimension-list-caller-20261220.md) remains covered separately. Two callers now run from entry through return, with call-site coverage for the other eleven.

The IDO layout and Windows Unicorn checks from [Note 3472](3472-game-actor-dimension-retail-tables-20261220.md) passed. Additional pointer lifetime and scaling variations did not improve the 122-word draft while retaining the frame and all table targets. The private study still differs in 195 body words. No production count change.
