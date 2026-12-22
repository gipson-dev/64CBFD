# Joint trail - 2026-12-22

func_150E9FE0 creates a trail between two points on joint 8. The only Game JAL is at 0x15028148 in func_150265CC. The caller subtracts the current time from the event time, sign-extends the low halfword and passes that lifetime with the primary actor, a flag byte and zero. The last two arguments are unused. The caller now declares the pointer return observed in v0 and still ignores it.

The 60-byte descriptor selects begin, emit and sample index 2. Sample slot 2 at 0x80089B64 points to func_150EA490. The builder and sampler now share the TrailWave type. The wave starts at phase zero with step 0x11111 and reads its base and amplitude from D_800A1410 and D_800A1414. The linked creator func_15134DAC requests 0x90 bytes, copies the descriptor to offset 0x18 and sets the initial timer to -60. On success the builder copies the 16-byte wave to offset 0x80 and returns the trail. On failure it returns null.

All 75 instructions and six relocation bindings match directly. The 384 MIPS cases ran the linked caller setup from 0x15028130 and the creator with controlled allocation and memcpy endpoints. Checks included signed lifetime wraparound, four flags, four actor IDs, both allocation outcomes and the entire destination including padding and adjacent canaries. Native 32-bit tests passed 65,536 cases at each of -O0 and -O2 and rejected eight mutations at both settings.

The private sampler harness now extracts the relocated TrailWave declaration separately from the sampler body. Both neighboring trail regressions passed 8,192 guest cases each and their native checks.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,680 converted functions matched with zero address drift. Of these, 3,974 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
