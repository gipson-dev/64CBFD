# Object setup mode jump table

[applyObjectSetupMode](../../conker/src/game/object_setup_mode.c#L8)
(`func_15083384`) now emits all 121 instructions and three relocations
directly. [Note 2837](2837-game-object-setup-mode-match-20261202.md)
describes its animation requests and flag updates.

The impact switch occupied 17 entries before the setup table in the old
compiler pool. This displaced the setup load from offset 0x124 to 0x168.
Compiling the same setup body separately lets the linker bind the table
directly to `jtbl_8009CD54` with a zero addend. Make checks all 30 entries
against the retail table at binary offset 0x241814. The two impact table
guards remain in place.

Run `python3 -B scripts/verify-state-selector.py` after the US build.
The two caller windows pass a full provider result or an unsigned byte.
The test covers 10,340 guest executions, including null and aliased child
pointers, and 2,610 native cases each at -O0, -O2 and -O3. It rejects
a changed animation and truncation of the setup argument.

The private link and production build matched the previous ELF. Of 1,475
objects only generated_AEB40.c.o changed. One load addend and its HI16/LO16
bindings changed in the fitted code. The 30 neighboring functions retained
their compiler output. The map, binary and progress CSV stayed identical.
All 5,919 converted functions matched with zero drift and the 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
