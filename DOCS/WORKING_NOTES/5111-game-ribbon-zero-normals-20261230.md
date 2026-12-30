# Game ribbon zero normals

When the cross product has zero length, both renderers set all three
components of the normal to positive zero. Writing the chained assignment
with X closest to the zero literal gives IDO the retail order of the two
floating-point moves. The initial pair and the loop use the same order.

| Renderer | Direct words | Guards before | Guards after | Word indices recovered |
| --- | ---: | ---: | ---: | --- |
| [drawParticleRingRibbon](../../conker/src/game/generated_E1280.c#L277) | 354 / 596 | 246 | 242 | 270, 273, 407, 410 |
| [drawCameraFacingRingRibbon](../../conker/src/game/generated_1D0840.c#L345) | 350 / 619 | 273 | 269 | 292, 295, 426, 429 |

Full-owner compiles changed exactly those eight words. The two frames,
all relocations and the other 31 functions stayed fixed. Each old guard
was restored separately in a private CSV and rejected as stale.

The selector 7 test compares all four moves directly with retail and
passes 256 dispatcher cases. The camera ribbon test also checks the
moves directly before restoring the prior order for the historical
suffix hash. Its replay passed 1,052 guest cases and 2,048 caller cases
per stream. The native test passed 992 cases at both -O0 and -O2 and
rejected 13 mutations. See [Note 5109](5109-game-ribbon-index-and-allocation-20261230.md)
and [Note 5110](5110-game-camera-ribbon-schedule-20261230.md) for replay commands.

The combined private and production links preserved the ELF and all
1,475 object hashes. All 5,919 converted functions match with zero
address drift. The rebuilt 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
