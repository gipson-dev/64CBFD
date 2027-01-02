# Type 46 distance update

[updateType46Distance](../../conker/src/game/generated_F2820.c#L98)
(`func_150C5568`) now emits all 79 words directly with its existing
`-Wab,-nosymregs` profile. A local union gives the new displacement
named X, Y and Z components for the comparisons and an array of three
floats for the length helper. The old values are captured before the
callback. The new values are read only if the record survives.

Both compiler profiles changed only raw words 52, 57 and 61. The
selected profile now matches the retail C.EQ.S operand order on all
three axes. The 64-byte frame, four relocations and 14 neighboring
functions stayed intact. The fitted object, private ELF and linked
binary matched baseline. The map matched after path normalization.
Production retained all 1,502 tracked object hashes.

[The verifier](../../scripts/verify-type46-distance.py) now requires
zero guards, compares the compiler output with the fitted and linked
US code and compiles the current body to check its native alias.
Separate fixture runs covered all 79 words across 1,416 guest cases,
72 alias cases, 988 access boundary pairs, 72 dispatcher cases and
288 cases with connected callbacks and helpers. The SDK32 harness
passed 2,430 cases per profile at -O0, -O2 and -O3. Its negative
controls were adapted to the named fields and array argument.
No live gameplay or hardware exception behavior was tested.

Game reaches 4,594 direct matches. Overall 5,229 functions now match
directly, leaving 690 guarded functions and 64,812 guard rows.
