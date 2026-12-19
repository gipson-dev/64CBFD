# Note 3364 - Wave vertex routines

The D4450 owner now uses the retained handwritten instructions for five wave paths. Each processes 16-byte vertices and updates the 12-bit phase. The routines use live registers across internal jumps and convert heights under the active FPU rounding mode.

| Entry | Words | Work |
| --- | ---: | --- |
| func_150A6FA0 | 72 | Displace heights for positive per-vertex amplitudes |
| func_150A70C0 | 66 | Apply a uniform amplitude |
| func_150A71C8 | 102 | Apply a uniform amplitude and adjust RGB |
| func_150A7360 | 111 | Adjust heights and RGB with per-vertex amplitudes |
| func_150A751C | 117 | Update displacement and normals using six continuations through V0 |

The Makefile identifies the 13 internal labels previously represented by separate zero-return bodies. They already belonged to their enclosing routines in the [inventory](2970-game-interior-label-inventory-and-retail-layout-reconciliation-20261210.md). Only five C entries change classification. No word guards were added.

All 468 restored words and the existing 32-word phase helper at func_150A76F0 match retail across ROM 0xD4450 to 0xD4C20 exclusive. A guest comparison starting at the five call sites in 1A48C0.s checked return and stack state, vertex buffers, canaries and phase for 200 cases across four rounding modes. Independent arithmetic checks covered 10,240 uniform-amplitude heights. These checks do not establish visual behavior.

The isolated and production builds reproduced the predicted ELF SHA-256 `0567073d4fb8ce15a7dc137f8cec102ed201590c458089c94c575404a8f59f10`. All 5,930 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

The handwritten restoration adds no exact C functions. The recount gives 5,323 / 5,520 (96.43%) overall and 4,650 / 4,847 (95.94%) in Game.
