# Motion and floor callback - 2027-01-02

[advanceMotionAndCheckFloor](../../conker/src/game/generated_15F680.c#L760)
(func_15133894) snapshots the position before motion. A descending actor
with flag 1 and a floor callback queries ground height. On a hit, a
non-null surface suppresses the callback when (flags & 0x60) == 0x40.
The callback receives the old position, ground height and contact vertices.
The caller in generated_1E30A0.c forwards the signed byte result as s32.

Keeping the s32 query result until after the surface load lets IDO assign
a0 to the pointer. Multiplication by zero resets the local to its new
role as the suppression flag. IDO emits a register clear. The 80 words,
four relocations and 80-byte frame now match without the three pointer
guards at +0xB8, +0xC0 and +0xC8. The other 30 functions did not change.

[Regression test](../../scripts/verify-motion-floor.py) checks direct IDO
output against both images. Its 1,536 MIPS cases cover the query gates,
null surfaces, flag bytes, callback arguments and signed return. The
isolated 32-bit native test runs 768 cases at each of -O0, -O2 and -O3
with strict aliasing disabled for the existing raw surface pointer access.

Private linking reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

For func_15160B74, introducing a local callback table, entry pointer or
byte offset across 120 source variants left at least 15 word differences.
Keep the three existing scheduling guards until a better match is found.
