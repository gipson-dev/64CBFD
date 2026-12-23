# Five-slot segment setup - 2026-12-22

The sole direct Game call at 0x1510BB5C in func_1510B9D0 passes the current display-list cursor in the delay slot and saves the returned cursor in s0. The image contains no aligned pointer to func_15100464.

The first two lookups rotate through the first three entries of D_80090324 every four ticks of D_800DD405. Each of the five binary states maintained by func_15100340 selects entry 3 or 4. The routine emits seven gSPSegment commands for segments 2 through 8. Each command uses the returned address unchanged, including 0x80000000.

Separate address locals and the placement of the extent local recover the 104-byte frame and stack offset 0x58. IDO emits all 100 instructions with nine relocation bindings. The final three words of the 412-byte slot are zero alignment padding. This completes the two functions in generated_12D7F0.c without guards.

For both raw and padded MIPS, tests at the function and caller fragment crossed all 256 frame-counter values with all 32 binary slot combinations. A hook checked each resource request and wrote the extent. Checks covered saved registers, cursor, input state, seven command pairs and adjacent bytes. Native SDK32 tests ran the same 8,192 combinations at -O0 and -O2. Both detected changes to the second frame, loop limit and slot index. Resource loading and GPU execution were outside these tests.

The frozen 541-slot inventory has 302 assembly entries covering 248,008 bytes with 167 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,749 converted functions matched with zero address drift. Of these, 4,018 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
