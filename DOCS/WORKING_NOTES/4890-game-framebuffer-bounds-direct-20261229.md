# Game framebuffer bounds direct match

[projectFramebufferBounds](../../conker/src/game/generated_FB600.c#L73) (func_150CE200) emits all 148 instructions directly. Compare the owner's unique ID first, scope both half extents to the projection success path and share the final success return. The 80-byte frame and all four neighboring raw functions and their relocations are unchanged.

The [pool checker](https://github.com/gipson-dev/64CBFD-Tools/blob/dc80a2d76cbba48b5463658efce8d36d169b03c4/check_framebuffer_bounds_150ce200_pool.py) recognizes the new whole-object text hash and verifies both literal references at owner offsets 348 and 352. Make binds .rodata to D_800A0800 for this object. The 291.0f pool remains checked. This removes all 14 word guards from [Note 2976](2976-game-projected-framebuffer-bounds-match-20261211.md).

The [regression](../../scripts/verify-framebuffer-bounds.py) checks the linked literal, registry, callback and dispatcher against US bytes. It rejected changed literal data, padding and a moved relocation. Guest coverage reached 145 words across 2,580 cases. Another 624 cases covered all 41 dispatcher words. Helpers are modeled. The SDK32 two-address fixture passed 2,555 defined cases per optimization level (-O0, -O2, -O3) and rejected three mutations. The older single-address fixture passed -O0 and trapped at -O2 and -O3 on both 84e02ac36 and this source. See Note 2976 for the object-size diagnostics. No sanitizer was disabled. The tests depend on local N333 data.

The neighboring controller passed 512 cases per stream. The identity handler passed 1,028 dispatcher cases and 1,024 native cases per profile.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
