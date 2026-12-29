# Game damped motion

[integrateDampedMotion](../../conker/src/game/generated_185560.c#L310)
(func_15158684) computes Z acceleration before X while retaining X, Y, Z
position write order. Seven words now match directly and word 101 needs
a guard, taking the total from 62 to 56. The inverse-time low relocation
moves from +424 to +428 in the raw 167-word routine.

[Tools 1a77e9a2](https://github.com/gipson-dev/64CBFD-Tools/commit/1a77e9a22123d4030c2accad827a07fc55d1f5c3)
pins the complete compiler output and motion body for this schedule.
Both owner profiles passed the renderer and emitter checks. Separate
mutations inside and outside the callback were rejected.

Run `python3 scripts/verify-damped-motion.py` after linking. The first
96 words match directly. The suffix proof compares seven public stores,
32 memory events and 27 floating-point operations under nontrapping
execution with disjoint globals, owner and stack. It permits the half-scale
operand swap at word 118. The guest checks cover 512 motion fixtures and
64 dispatcher cases. Native 32-bit runs passed 512 cases per profile at
-O0, -O2 and -O3 with undefined behavior traps. IDO still warns about
unrelated pointer and integer arguments elsewhere in the same owner.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
