# Game script query direct match - 2026-12-28

[evaluateScriptQuery](../../conker/src/game/generated_CB3D0.c#L171) (func_1509E3DC) emits all 151 words directly from IDO -O2 -g3. The original 24-byte frame, 25 bindings and two trailing alignment words are intact. All 32 guards are gone.

## Recovery

An explicit default path keeps the unsupported command return separate from the null-actor cases. Sharing two unsigned words between the distance calculation and the X/Z coordinate packing restores the four register choices. Coordinates still truncate through s32 before packing. The unsigned distance arithmetic retains its 32-bit wrap.

The switch starts 0x6C bytes after jtbl_8009F304. Binding the owner's .rodata at that address lets the compiler's original addend reach 0x8009F370. The [build check](../../scripts/verify-script-query-table.py) validates all 22 command targets and their text relocations. The neighboring command handler keeps its own guards.

## Verification

- [The regression](../../scripts/verify-script-query.py) checks the 612-byte slot, switch and 92-word variadic caller against US data. Redirecting case 0 to case 1 failed as expected. Raw and fitted instructions bind to the same retail words.
- All 151 instructions ran across 2,264 modeled MIPS cases. Native SDK32 exercised the current C function and caller in 2,664 cases at each of -O0, -O2 and -O3. The fixture models helper calls. Hardware and visual gameplay were outside these checks.
- Only generated_CB3D0.c.o changed among 1,475 production objects. The three neighboring functions kept their code and bindings. The independently predicted and production ELFs are byte-identical to the prior build, including all 20,292 symbols. Map, binary and progress CSV are unchanged. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match with zero address drift, 132 retained assembly entries passed the audit and the complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The guard-free count is 4,968 of 5,919 (83.93%), including 4,351 Game, 437 Init and 180 Debugger. The remaining 82,287 rows cover 951 functions (895 Game, 55 Init and one Debugger).

## Other trials

The seven-guard map trail variant again reversed two public reads and was rejected. The remaining Debugger float display trials still require five register guards. Neither change entered production. The compiler profile screen also identified func_150B6E3C for follow-up. Verify the active object override and its constant pool before comparing schedules.
