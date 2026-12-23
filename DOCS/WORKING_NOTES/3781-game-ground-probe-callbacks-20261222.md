# Ground probe callbacks - 2026-12-22

The classification dispatcher func_15158D2C calls D_8008AFD0[handler] at 0x15158F60. The retail pointer scan found one aligned table entry for each of these callbacks and no direct Game JALs. Each takes the effect record in a0, reads the attached actor at +0x18, and passes the probe result at +0x34 to the effect emitter.

| Slot | Callback | Hit effect | Hit sound | After either outcome | Words | Bindings | Guards |
| --- | --- | --- | --- | --- | ---: | ---: | ---: |
| 1 | func_151A9AA4 | 3 | 0x11 / 0x5208 | func_151ABE00 | 63 | 6 | 6 |
| 4 | func_151A9DC0 | 2 | 0x11 / 0x5208 | None | 64 | 5 | 7 |
| 5 | func_151A9EC0 | 2 | 8 / 0x6978 | func_151AA264 then func_151ABE00 | 66 | 7 | 6 |

Height at actor +0x118 must exceed -9500 to use height plus 100. Equality takes the actor Y plus 150 fallback. All three probe down 300 units. On success the effect uses the reported hit height.

A local height value and common declaration order recovered all three 64-byte frames and spill offsets. The only guarded changes permute the opening loads, X store, constant setup and, in slot 4, the position pointer setup. The private comparison checked equal word and relocation multisets in each block and exact equality everywhere else. No instructions were inserted or removed.

Each raw and padded callback passed 1,024 direct cases and 1,024 through the dispatch fragment starting at 0x15158F40. Controlled callees checked stack depth, arguments and call order, changed the actor link during the probe, and supplied hits and misses. SDK32 passed 65,536 cases per callback per optimization level at -O0 and -O2. Both builds detected changes to the threshold, effect kind and sound. The classification loop and actual effect and sound implementations were outside the fixture.

The frozen 541-slot inventory has 320 assembly entries covering 254,140 bytes with 185 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,731 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
