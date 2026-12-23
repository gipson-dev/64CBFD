# Animation clip request - 2026-12-22

func_15063E84 returns the requested unsigned clip number on success and 999 on rejection. It requires flag 0x4000, zero at actor offset 0x28, nonpositive vertical velocity, a different current clip and clear state bytes 0x95 and 0x27. Only modes 0 and 2 can proceed. A nonzero command also requires an inactive jump lock.

Option bit zero sets disable_jump to 20 before the second mode check. A nonzero command in mode 2 can therefore return 999 with the lock changed. On success the routine assigns mode 1 for a command or 3 otherwise, stores the low command byte and sets disable_run and unk83 to 255.

The existing struct127 and struct126 fields and the caller's prototype reproduce all 71 instructions directly with IDO 5.3. The target has no relocations or word guards. The owner retains the separate -Olimit 5000 profile for func_15065A5C. Its 34 direct calls are the only Game JAL sites. The guard CSV is unchanged.

Raw and padded code were byte-identical. MIPS checks ran 4,096 direct cases and 64 controlled inputs at each of the 34 real JALs, including the delay slots. These checked return values and the complete actor and extension buffers. The 6,272 cases included 864 accepted requests, 5,204 early rejections and 204 late rejections, 102 of which started the lock. SDK32 passed 65,536 cases each at -O0 and -O2 with undefined behavior traps. Both profiles rejected changes to the lock duration, return value and command write. The full command dispatcher was not executed.

The frozen 541-slot inventory has 331 assembly entries covering 260,780 bytes with 195 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,720 converted functions matched with zero address drift. Of these, 4,004 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
