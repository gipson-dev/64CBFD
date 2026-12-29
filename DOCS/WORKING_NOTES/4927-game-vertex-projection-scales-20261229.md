# Game vertex projection scales

[func_15109120](../../conker/src/game/generated_135D00.c#L341) projects texture coordinates for sixteen vertices in the selected view. IDO now places the horizontal and vertical factors in adjacent pool entries at D_800A24A0 and D_800A24A4. Native builds retain the runtime variables for callers and mutable fixtures. Make checks both literal values, the four relocation sites, their addends and the function size.

The change removes five guards at offsets 0x1B0 through 0x1C0. Three later guards at 0x244, 0x260 and 0x268 expect different raw floating-point registers and retain their original replacements. The 185-word function still requires 94 guards. The threshold at D_800A249C stays separate because literalizing it left three instructions out of order.

## Verification

- Compared retail, raw and fitted execution in 608 guest cases. The native SDK32 harness used the current owner's OwnerBytes135D00 typedef and matched 4,096 executions across O0, O2, O3 and LTO.
- Verified the ten fitted neighbors. Only generated_135D00.c.o changed among 1,475 tracked objects. Predicted all 22 changed ELF bytes from symbol and string ordering. The production ELF matches that prediction. The binary, map and progress file are unchanged.
- Verified 5,919 linked matches and the 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. There are 73,067 modifying rows and 2,851 checks. Debugger retains zero guarded functions.
- This change concerns the N64 compiler and linker. It makes no gameplay or hardware claim. Private evidence is under conker/build/asm-4927-private.
