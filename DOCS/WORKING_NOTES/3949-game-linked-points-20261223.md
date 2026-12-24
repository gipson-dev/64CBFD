# Linked trail point updates - 2026-12-23

The two entries of D_80088C10 at ROM 0x22D6D0 and 0x22D6D4 are the sole literal pointers to func_15107924 and func_15107E48 respectively. Neither callback has a direct Game JAL. Both read the actor link, reject inactive or stale actors, snapshot the point at owner+0x14 and refresh fractional points on movement. The second also rejects a missing matrix.

Removing both temporary point pointers lets IDO reuse the address expression directly. Keeping just one pointer still gave the oversized frame. The actor route now matches all 63 words with a 64-byte frame and the matrix route all 67 words with a 56-byte frame. Each has two matching call relocations. The 11 and nine guards from Notes 2027 and 2083 are gone. The padded 37-function object is unchanged.

The focused semantic tests used the new C and the independently bound compact words against retail and the installed ELF. The actor suite covered 96 cases and 62 reachable words. The matrix suite covered 363 connected cases, 65 reachable words, 48 alias cases and 190 fault observations at 44 boundaries. Ten original dispatcher windows exercised the matrix callback. Native 32-bit checks passed 4,096 cases per function at each of -O0, -O2 and -O3. Eight actor mutations and fourteen matrix mutations failed as expected. Historical guarded-image assertions were replaced for this audit by direct object and whole-image comparisons. No gameplay test was run.

Production Make preserved all 1,475 object hashes, ELF, map, binaries, four progress files and 189,088 protected Game bytes from 2f2d437d. All 5,888 converted functions match, including 4,103 without word patches. There are 95,609 guard rows. Independent verification of the 67,108,864-byte US ROM returned SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next renderer investigation

The remaining assembly in this file is func_151067B8. At 0x15106928 through 0x15106944 retail uses lwc1 and sub.s on adjacent 12-byte trail points. The alternate game_133190.c reads these fields as signed integers and converts them to floats. A replacement needs MapTrailPoint coordinates and the original order relative to the rendering calls. No alternate body was installed.
