# Record priority - 2026-12-22

func_150AF200 checks the global disable byte D_800CC3D4 before looking up either record. It uses each record's offset from D_800DBEF4 divided by the 0xA0-byte stride to index D_800DBF94. If bit zero is set for the first record, it issues command 0x3F with 0x6E00. Otherwise the alternate can trigger 0xEE00. As in retail, both IDs must refer to valid records when looked up. The caller ignores the return register and the disabled path sets no result, so the declaration now returns void.

All 56 words and 18 relocation bindings match directly. The existing D_8009F7B8 binding for this file is unchanged. The MIPS harness ran 6,144 calls through func_150B003C using controlled record lookups, then 1,536 with the linked func_151149AC searching populated tables. It checked both category branches, the early exit and priority when both records qualify. The command receiver and category setup were controlled. Native 32-bit tests ran 131,072 calls at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,660 converted functions matched with zero address drift. Of these, 3,954 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
