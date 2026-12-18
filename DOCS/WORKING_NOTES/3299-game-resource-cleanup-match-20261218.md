# 3299 - Resource cleanup

The direct call at 0x15018CC4 in `func_1501878C` (ROM 0x46174) takes no arguments and consumes no result. The routine exits when there are no pending entries. A nonzero grace counter allows a pass even during a pause.

The active range is reset before processing. Expired entries release their allocation and receive the invalid pointer sentinel. Entries flagged for transfer call `func_10006240` and free the temporary allocation. The code reloads the state after those calls before clearing bit 0x40. Pending entries update the bounds for the next pass.

## Match evidence

The original C compiled to 125 words. The revised C uses an explicit stack limit at offset 0x40, a separate transfer offset and a signed store for the invalid pointer. It compiles to the retail 129 words at ROM 0x13A8B4 with a 96-byte frame. Of these, 85 match directly. The other 44 expected-word checks cover the sentinel lifetime, instruction scheduling, branch delays and register allocation. Eighteen involve relocations. The 26 relocation sites matched independently assembled retail code in five layouts.

Each of retail, original C, revised raw C, padded object and private Make ELF passed 1,524 guest cases. The tests cover all 129 retail words, including callbacks changing the pending range. Invalid range tests stop at the error callback. Native tests passed at -O0, -O2 and -O3 with undefined behavior traps and rejected four mutations. These tests model provider calls and do not establish gameplay behavior.

All 13 neighboring routines, 5,947 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged. The production ELF matches the independent prediction. SHA-256 `a127f2de4a2febf94e50880c39921313bfe96f6535477f7993080a44eb123cf9`.
