# 3286 - Command text

## Behavior

Retail `func_15065A5C` calls the routine at ROM 0x96C34 and 0x96DB4. Its current C version lacks both calls. The caller remains unmatched. The request passes `func_150807F4` as the callback for event 0x20. The adjacent cleanup routine releases the extra buffers when the prefix was present.

A normal request can prepend entry 67. The prefix terminator becomes 0xBD and the main text retains its terminator. Event counts are half the resource byte counts, with the combined count stored as a byte. The prefix events precede the main events. Retail rechecks the primary pointer after loading the prefix and assumes a valid prefix, allocations and returned window. These assumptions are preserved. The published request uses duration 100, white RGB and coordinates 78, 48, 9.

## Match evidence

The 72-byte frame and 240-word length match directly. IDO emits 213 words in place. The remaining 27 guards reorder existing instructions in three ranges, with 10 affected relocation rows. No branch or call opcode changes.

- Words 143–147 move the independent event count store and prefix reload before the main resource address setup. The unconditional branch still executes the last instruction in its delay slot.
- Words 161–162 exchange the low address calculation with completion of the flags constant in a separate register.
- Words 209–231 schedule writes to distinct request fields, coordinate globals and outgoing arguments. Both sequences finish all writes before the window provider executes. The original call delay slot stores the third coordinate.

All 85 relocations agreed with retail assembly at five link layouts. The other ten functions in the translation unit remained unchanged, including its assembly inclusion. The ROM, unpatched C object, padded object and private Make image passed 218 MIPS cases covering all 240 words. The guest harness checks the complete request at submission, including the delay slot. Native 32-bit GCC passed at -O0, -O2 and -O3 and rejected four mutations. The harness allows unused variables for the IDO frame pad. Service calls are simulated. No gameplay or hardware acceptance is claimed.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `3f4e36db9f066d3bf05884b5082177a6d59d16cd0d299db3e48d25ff204ebe3a`.
