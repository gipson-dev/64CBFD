# Cubic trail curve builder - 2026-12-23

The compiler now emits all 168 words of func_15106214 directly after binding ten calls. This supersedes the six frame and scheduling guards in [Note 2589](2589-game-map-trail-curve-guarded-byte-match-20261120.md). The two direct callers are func_15105CE0 and func_1510608C at ROM 0x1332BC and 0x1335D4. Both pass a MapTrailRecord133190 pointer. The US image contains no aligned literal function pointer.

## Source change

Use the returned segment array and select first[i] inside the loop. Passing the three member addresses directly to func_15146078 avoids advancing three extra pointers through byte casts. IDO then reproduces the 128-byte frame and defers the segment assignment until after the positive piece count check. Declaring parameter before step places the cached reciprocal at SP+0x78. The cached step remains constant across helper calls. The failure path still clears the normal and binormal.

## Reproduction

Run python3 -B scripts/verify-15106214-curve.py in the configured Linux build environment. It compiles the current owner, checks the guard inventory, binds the raw function against the US input, and compares every word. The guest oracle covered all 168 words across 320 cases with modeled providers. The 32-bit native harness passed 160 cases per optimization level at -O0, -O2 and -O3 and rejected changes to a control point, the fallback condition and the cached step. Two existing pointer/integer warnings at func_1510761C calls remain. Full caller execution and gameplay were outside this check.

Targeted Make rebuilt only generated_133190.c. All 1,475 objects, progress files, ELF, map and binary matched the frozen baseline. The protected data audit passed for 189,088 bytes. The follow-up dry run reported current targets. The US ROM reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The recount remains 5,889 of 5,889 exact with zero address drift. The guard table has 95,632 rows. 4,104 converted functions have no guard rows. The assembly inventory remains 162 of the original 541. The sibling port was left unchanged.
