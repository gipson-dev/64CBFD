# Game billboard offsets

[attachActorBillboardPair](../../conker/src/game/generated_100810.c#L71) (func_150D3360) now emits 367 of 450 words directly, up from 364 in [Note 4904](4904-game-billboard-descriptor-stores-20261229.md).

Assigning both offsets before the first billboard dimensions moves the D_800A09E8 load ahead of the width constant. Words 198, 199 and 261 now match directly. The [store check](../../scripts/verify-paired-attachment-stores.py) protects these three and the five previously recovered stores. Four guard inputs changed at 196, 197, 259 and 260. The 520-byte frame and 35 relocation sites remain intact.

A private five-literal trial cut the candidate to 69 guards but lost the direct width store at 258. Compiling that routine separately also grew func_150D4300 from 1,720 to 1,732 bytes by introducing cursor reloads. Keep the shared file and existing trail pool until both issues are resolved.

All 11 neighboring raw functions stayed unchanged. The guest replay passed 384 cases per stream including 192 through the caller. The 255,420-byte trace and 131,368-byte buffer comparisons passed. Native builds at -O0 and -O2 matched and rejected both mutations. The spray, linked trail, Debugger float and retention checks passed. The tests use simulated providers. Gameplay was not tested.

The fitted object and private ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. All 67,108,864 US ROM bytes matched with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The host entry remains unchanged.
