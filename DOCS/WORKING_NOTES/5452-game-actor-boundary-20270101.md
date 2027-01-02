# Actor boundary constraint matches directly

Starting at d3d02a6bc, [constrainActorToBoundaryGroup](../../conker/src/game/actor_boundary.c#L9)
(func_15055E50) uses the square root expression directly in the nearest
boundary comparison and projection. IDO shares the result. The function
now emits all 192 words directly. All 20 guards are gone.

The new source uses the existing literal-unit recipe in game_83300.
The compiler emits the 0.1f distance bias at offset zero. Make checks
the pool and both references before binding it to D_8009943C.
Removing that float from the shared pool moves the reaction jump table
from offset 12 to 8 in the compact object. Its existing low relocation
check now expects 8. All 59 destinations and 304 reaction words were
verified. The complete fitted object is identical to the prior build.

[The boundary verifier](../../scripts/verify-actor-boundary.py) compares
the compiled and linked slots with the US image. It runs 3,000 guest
cases and compares native O0 and O2 with those results. Cases include
missing groups, height gates, clamping, exclusions and allowed cylinders.
Changing the bias to 0.2f fails the native comparison. The adjacent
vertical-motion suite passed 4,032 guest cases and its native checks.
No hardware or gameplay test ran.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
