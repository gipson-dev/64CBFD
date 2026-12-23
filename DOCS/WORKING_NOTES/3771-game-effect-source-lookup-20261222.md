# Effect source lookup - 2026-12-22

func_151A6BD8 searches D_800DCE50 for the first type 0x2C entry whose source pointer matches the argument. The two signed indices at D_800A5770 select columns 35 and 95. Each column visits row zero before row one, with a 0x1A0-byte row stride. The chain uses the next pointer at 0x08, the type byte at 0x13 and the source at 0x28. A null source is a valid comparison value. Only an exhausted search returns NULL.

The sole direct Game call is at 0x151A6B78 in func_151A6B68 (Note 3655). That caller reads the link at 0x38 and submits command 0x60034 with the pool index or -1 when no linked object exists. The tests enter the actual caller and intercept func_1505D024 at the submission boundary.

The default IDO profile emits 45 words. IDO advances the column before scanning the rows and prepares the next row before walking the chain. Retail delays the column increment, advances the row in the branch-likely delay slot for an empty head and advances it after exhausting a nonempty chain. Ten guarded entries restore this schedule and the branch distances. The 46-word result keeps all four relocation bindings and the full owner object is unchanged.

Both raw and guarded MIPS passed 4,096 direct lookups and 4,096 calls through func_151A6B68 each. Cases include empty heads, one- and two-node lists, duplicate matches, wrong types, missing links and null source pointers. The table and nodes remained unchanged. SDK32 at -O0 and -O2 with undefined behavior traps passed 65,536 cases each and detected mutations to the type, row count and search order. The table layout assumes 32-bit pointers.

The frozen 541-slot inventory has 332 assembly entries covering 261,064 bytes with 195 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,719 converted functions matched with zero address drift. Of these, 4,003 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
