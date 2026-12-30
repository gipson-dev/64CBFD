# Game burst velocity scheduling

[func_151A6F00](../../conker/src/game/generated_1D43B0.c#L79) now
matches all 315 instructions and 23 bindings directly. The explicit
exits in kinds 0 and 1 keep each Z velocity store before the branch.
IDO folds away the source jumps, emits both empty delay slots and
recovers the six affected branch distances. The frame remains 360 bytes.

## Verification

Run [verify-actor-burst-consumer.py](../../scripts/verify-actor-burst-consumer.py)
in WSL after building the US image. It compares the current IDO object
and production object, resolves all bindings against retail and verifies
six direct callers at 0x150292D4, 0x150293E8, 0x1506A6E4, 0x150B28DC,
0x150DF288 and 0x151A6DD0.

The installed source passed 960 guest cases across velocity kinds,
allocation outcomes and callback mutations, plus 18 signed-count prefix
cases and four divisor fault checks. The native 32-bit harness passed
108 cases per profile at -O0 and -O2 and rejected the wrong-count
control. These checks cover modeled helper calls and defined fields.
They do not establish live gameplay or native behavior on division by zero.

All six neighboring functions retained their code and relocations.
The private object and ELF matched baseline. Focused Make preserved all
1,475 production object hashes, the ELF, map, binary and progress CSV.
All 5,919 converted functions matched with zero drift. The 67,108,864-byte
US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
