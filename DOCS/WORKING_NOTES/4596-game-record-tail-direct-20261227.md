# Game record tail direct match

[markRecordAndTrimTail](../../conker/src/game/generated_6B280.c#L9) (func_1503DDD0) emits all 37 instructions and four relocations directly from C. The normal object layout adds the three zero padding words in the 160-byte slot. This retires all 16 guards from [Note 717](717-game-trailing-marked-record-compactor-match-20261002.md).

The selected record receives state 2. A descending index then visits the last active record, continuing while bit 1 is set. The live count prevents an access at index -1 when the last record is removed. Testing the halfword as unsigned restores the retail LHU. The index replaces the former pointer decrement and preserves the compiler's separate count and address calculations.

## Verification

- Run [verify-record-tail.py](../../scripts/verify-record-tail.py) after building. It checks fresh IDO code, the fitted object, the ELF and US ROM, including the real packed-row caller func_1508EE0C and clear routine func_1508EDBC. The sole direct Game call at 0x1508EF00 passes the low 12 bits of a type 3 entry.
- The MIPS checks exercised 4,608 direct cases and 4,097 caller cases. They cover every mark pattern for zero through eight records, the upper bound and negative direct input, including unrelated high bits in state. Native SDK32 with undefined behavior traps passed 4,608 cases per profile (-O0, -O2 and -O3). Each rejected a mutation that accepted an index equal to the count. Live gameplay remains untested.
- The fitted object matched the previous build byte for byte. All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Make still reports duplicate recipes. All 5,919 linked C functions match without drift, 132 assembly entries remain, and the 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,952 guard rows remain across 934 Game, 56 Init and one Debugger function.
