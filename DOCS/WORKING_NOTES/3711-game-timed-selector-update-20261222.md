# Timed selector update - 2026-12-22

func_1513CFE4 selects func_151BE6CC through D_80089D60 index 42 at 0x80089E08. It subtracts the elapsed tick count from the signed timer. Only a negative result triggers the two random draws. The first selects an entry from 96 through 99 using a local copy of D_800AA7A8. The second reloads the timer to 3 through 10. Each call moves the value toward its target using the original single-precision factor.

The typed record preserves the payload at offset 0x110. The 47 words match directly with eight relocation bindings and no guard. The MIPS harness ran 960 cases through the linked dispatcher with controlled random values and compared the entire 376-byte record. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The prior tests for func_151BE4B8 and func_151BE558 compared the complete owner against an earlier snapshot. After verifying the earlier source against the pre-change version and comparing both padded objects, the two harnesses were rerun against the current owner and raw object.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,652 converted functions matched with zero address drift. Of these, 3,946 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
