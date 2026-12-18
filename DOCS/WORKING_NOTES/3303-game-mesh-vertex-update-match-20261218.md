# 3303 — Mesh vertex update

The Game owner `conker/src/game/generated_142560.c` replaces the placeholder for `func_1511B7D4`. This resolves the code-generation hold in [Note 3019](3019-game-mesh-vertex-update-stack-contract-hold-20261213.md). The registry at 0x80088D2C in [22D710.rodata.s](../../conker/asm/data/22D710.rodata.s) points to the callback.

A zero word at record + 0x3C selects the preceding two records and initializes the table cursor. The other path inherits pointers at entry SP minus 52, 48 and 4, with zero vertices to process. The angle cache and countdown still run. No reliable upstream stack priming guarantee is known. Native code requires `meshStackPointer` and `meshVertexBuffer` to map these guest addresses.

Both builds emit 148 words with a 144-byte frame. Of these, 46 words match directly and 102 use expected-word guards for stack addressing, scheduling, register choices and reassociation of wrapping integer additions. The guard derivation uses each raw instruction once. All ten relocations survived five link layouts. The assembly processor retained all 83 neighboring function identities.

The original dispatcher and each object passed eight primed or unprimed comparisons. Four unprimed cases faulted on the first invalid parent as in retail. This is a guest observation, with no gameplay crash claim. The compiler reads the second parent once on the changed-first-angle path. The padded variant restores the original second read. Both objects passed 192 vertex comparisons with modeled trigonometric calls and all instructions visited. Native GCC at -O0, -O2 and -O3 passed 512 cases per level using explicit stack and buffer adapters.

Private Make and production matched the prediction. ELF SHA-256 `4b3b2b1e3288c8ac3a4110fc00bfd9e30b0a762551f4e23adda786c72f2b59c9`. Five symbol-table entries changed order. The other 5,947 named routines, 1,454 objects and 189,088 protected bytes remained fixed. The recount is 5,266 of 5,526 with 260 remaining and no address drift.
