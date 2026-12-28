# Game actor envelope - 2026-12-28

[startActorOscillationEnvelope](../../conker/src/game/generated_15ABA0.c#L42) (func_1512D748) emits all 142 words and four relocation sites directly. Computing the cumulative times before reading release and peak, storing phase endpoints in order, then clearing elapsed time and amplitude reproduced the retail register schedule. The release slope precedes phase and mode. The unsigned conversions, arithmetic order and initialized stack local at SP+4 are unchanged.

## Verification

Run [verify-actor-envelope.py](../../scripts/verify-actor-envelope.py) in WSL after building the US image.

- Raw IDO and fitted code agree before binding and match the linked and reference bytes after binding. Both neighboring functions retained their code and bindings.
- The guest model passed 3,215 cases and 91 paired access cuts, including all 256 values at each preset byte. The wrappers passed 1,545 cases. Native 32-bit SDK tests passed 3,212 cases per profile at -O0, -O2 and -O3 and rejected nine mutations. No hardware FPU exception or gameplay claims.
- The private fitted object, all 1,475 production objects, ELF with 20,292 symbols, map, binary and progress CSV remained identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

Removing 25 guards leaves 82,684 rows across 964 guarded functions (908 Game, 55 Init and one Debugger). Functions without guards now total 4,338 of 5,246 Game (82.69%) and 4,955 of 5,919 overall (83.71%).

A separate private exponent bitfield trial for func_16000F8C still differed in five words. Its guards and source are unchanged.
