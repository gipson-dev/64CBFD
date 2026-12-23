# Actor point effect dispatch

The calls at 0x15029178, 0x150822D0 and 0x151D4FF8 pass an actor, a byte channel and a context. None consumes a result. Type 99 bypasses both the actor update and the effects. Otherwise the update runs even if the point lookup fails. Only a valid low byte triggers the surface query, common effect and type switch. The switch includes five explicit no-op cases and a separate fallback.

The dispatcher shares 161520_actor_point_effects.c with func_15138BC0. Compiling only that unit with -Wo,-no_const_in_reg preserves the neighbor and avoids saving a fourth register. The owner no longer references the assembly body. The 135-word compiler output uses a 112-byte frame and 17 relocations. Retail loads the surface pointer once before the switch for cases 3 and 2. Fourteen guards insert that load, omit its two duplicates, adjust nine branch displacements and bind two table relocations. All 20 table entries correspond to the same targets after that shift. Deliberately stale word and relocation checks failed as expected.

Correcting the return type to void in both C callers removed 25 guards from func_15081E78 and changed the expected stack store at +0x2C8. That caller now has 37 guards. The project total fell by 11 to 94,115. The revised caller passed 2,400 cases each for retail, raw and padded MIPS across all five direct call sites. Both padded callers and the owner matched their original objects.

The private Unicorn test placed the longer raw function at a separate address to avoid overlapping the next helper. The compiler table and retail table produced identical helper calls and arguments across 1,560 cases, with types from -2 through 101, five validity values and three channels. The padded function matched retail after relocation. Native 32-bit builds at -O0 and -O2 passed the same cases and detected changes to the type 9 predicate and case 17. The tests used instrumented helpers. Visual effects remain untested in gameplay.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,829 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 222 remaining assembly functions occupy 184,816 bytes with 83 frames for further review.
