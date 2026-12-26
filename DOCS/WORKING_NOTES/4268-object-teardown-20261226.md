# Object teardown

## Game

The two dispatch tables at 0x8008F94C and 0x8008F958 each contain a single non-null callback at index 1. Both callbacks pass the incoming object to func_150F02A0, which follows the link at offset 0x60 and clears the indexed word at base + 0x12C + 4 * index.

- func_151A8584 (teardownObjectWithCallback) dispatches func_150F0260 when selected, releases handles and calls func_15169804.
- func_151A85D4 (freeObjectWithCallback) dispatches func_150F0280 when selected, releases handles and calls func_15169824 to detach and free the object.

Both wrappers now pass the object explicitly through typed callbacks. Keeping a local copy for use across calls recovers the retail register saves. Each emits all 20 words and four relocation sites directly, removing 11 guards per wrapper. All 21 neighboring compact functions retained their instructions and relative relocations.

## Verification

[Teardown regression](../../scripts/verify-object-teardown.py) checks IDO output and runs the two linked table entries across three selectors and 256 slot indices each. All 1,536 MIPS cases passed with the real slot clear and stubbed handle, detach and allocator services. Native tests with instrumented callbacks verified six dispatch paths each at -O0, -O2 and -O3.

Focused production Make preserved 1,475 object hashes, ELF, map, binary and progress rows. The unrelated duplicate recipe warning for generated_49D30.c.o remains. All 5,919 linked C functions match without address drift. The 132 assembly slots remain intact. Independent verification reproduced the 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

1,280 guarded functions remain across 92,660 rows. Game has 1,213, Init has 61 and Debugger has six.
