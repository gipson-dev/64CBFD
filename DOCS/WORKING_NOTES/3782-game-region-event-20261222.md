# Region event handler - 2026-12-22

func_15149434 selects D_8008A8D8[44] using the record type at +0x13. The only aligned retail pointer to func_151A5F70 is at 0x8008A988. No direct Game JAL was found. The signature follows the existing table declaration with a struct260 header, a 32-bit event address and a byte command.

Command 0x35 scans the event's byte list for the ID at record +0x2C. A nonpositive count skips the list. On the first match the handler checks the linked source byte at +0x14 for exactly one. It passes the source, parameter, flag masks one and two, and the two header bytes to func_151A6068. It then reloads the source pointer, clears the current source flag and copies the event's value to record +0x38.

The indexed loop compiles directly. IDO produces 62 words, a 64-byte frame and one JAL binding. Seven guarded edits form the embedded link before the source load, use the original record base for both header bytes and move the link save and reload from stack offset 0x28 to 0x2C. The two base registers differ by 0x28 throughout those header loads.

Raw and padded MIPS each passed 4,096 direct cases and 4,096 through the retail dispatcher. Tests covered invalid commands, nonpositive counts, duplicate IDs, all flag combinations and post-call changes to the source pointer and event value. The controlled callee checked all six arguments. SDK32 at -O0 and -O2 passed 65,536 cases per profile and detected independent changes to the command, flag mask and post-call source selection. The implementation of func_151A6068 remains assembly and was outside the fixture.

The frozen 541-slot inventory has 319 assembly entries covering 253,892 bytes with 184 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,732 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
