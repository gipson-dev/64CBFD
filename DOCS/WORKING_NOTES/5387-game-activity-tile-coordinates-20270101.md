# Activity tile coordinate packing

[updateActivityTileOrigins](../../conker/src/game/generated_10CD70.c#L36)
initializes the fade pointer with the three-slot loop index. After finding
the tile command it reuses the signed opcode temporary for the lower
coordinate, leaving the activity flag separate. IDO combines the two
reads of the nonvolatile command word into one load. The source keeps
the unsigned product and masks the result to twelve bits when packing.
Conversion of an out-of-range unsigned sum to s32 depends on the target
compiler's signed conversion behavior.

Both compiler profiles changed only the same eleven instructions and
two relocation sites in func_150DF920. All twelve neighbors stayed
fixed. IDO now matches 170 of 172 words and all 12 relocations. The
remaining guards at 0x180 and 0x1A0 exchange equality branch operands
when testing G_ENDDL. The verifier derives these swaps independently.

Run python3 scripts/verify-activity-tile-origins.py from the project root.
The guest suite exercised 305 cases in four rounding modes and reached
170 words. The signed division correction is unreachable for a byte.
The 192 caller cases covered all 43 caller words. Native tests ran both
call routes under -O0, -O2, -O3 and LTO for 8,192 executions and detected
seven mutations. The fixture uses big-endian command storage and bounded
coordinate inputs. No gameplay or hardware test was performed.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5392-private.
