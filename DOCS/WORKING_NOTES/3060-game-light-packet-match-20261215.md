# Per-view light packet in `func_1515EC78`

The [Game owner](../../conker/src/game/generated_18A8F0.c) now emits all **191 words directly from C**. The old zero-return stub differed at 183 words. The US routine occupies `0x1515EC78..0x1515EF74` (prepared ROM `0x18C128..0x18C424`, ends exclusive). The 128-byte frame and all three relocations match. No new word patches were added.

The installed ELF has **5,022 / 5,527 (90.86%)** exact C functions. Game has **4,349 / 4,854 (89.60%)**. Init and Debugger remain at 492/492 and 181/181. Zero addresses drifted. The 95% target is 5,251, leaving 229 more matches.

## Recovered behavior

- The caller passes a light record, view index, packet pointer, three signed sample coordinates and flags. The 35-word window from the original `func_1515D914` at `0x1515E0C8..0x1515E154` skips the call when byte 4 is set. Otherwise it calls at `0x1515E108` and submits the restored packet pointer at `0x1515E150`. The return register is overwritten. The alternate reconstruction was a reference only. The retail call establishes the seven-argument interface.
- The signed X coordinate at offset 14 selects the position source. When X is -32768, Y and Z encode the high and low halves of a guest pointer to three floats. The routine truncates them before calculating direction. The C code preserves 32-bit subtraction before converting each difference to single precision.
- With flag 2 set, the routine scales the world-space direction to length 127. Coincident points use positive X. With the flag clear, the default is positive Z. Only position is cached. A miss calls the 40-word assembly routine `func_150A7960` with a matrix at `D_800D9C10 + 64 * view`, then stores the three halfwords and sets that view's bit. The packet receives duplicate colors and positions, a direction and a strength byte.
- The four cache entries fit the space before the strength byte. Tests exercise indices 0 through 3. Out-of-range views, invalid guest pointers and floating-point hardware exceptions remain outside these checks.

## Verification

The existing five-stage IDO O2/g3 no-unroll build produced the retail layout after reordering locals, using one integer for the view mask and later loop index, and preserving the zero-distance assignment order. Both padding paths agree with independently assembled retail code. All 34 neighbors, literal pools and 56,510 prior patch rows stayed fixed. Warning 712 in `func_1515FBC4` predates this change. Thirty GNU links across five layouts and three incorrect-binding controls passed.

The [focused tests](../../tools/tests/test_game_light_packet_1515ec78_match.py) run a [private US replay](../../tools/experiments/game_light_packet_1515ec78_match.py). SDK32 checks ran 512 inputs under each of three optimization profiles with a modeled transform. All 1,536 executions and 39 negative controls passed. The optimized native test initially recursed in its freestanding square-root shim. The final harness uses a single-precision SSE square root. The Game source uses the SDK intrinsic.

The guest tests executed the original matrix helper, compared retail, raw and padded streams, and covered overlapping output, cache hits and misses, wrapping differences and both direction defaults. All 3,072 complete executions, including 1,536 through the caller window, and 3,858 interrupted executions agreed. The only unvisited word is index 77. The zero-distance branch executes its duplicate at index 66 and jumps to 78. The other path jumps from 75 to 81. No branch targets 77.

Focused regressions covered 379 shade cases plus 128 connected cases, 3,939 distance triggers, 2,050 phase cases, 864 dispatches and 16 connected paths. Both tools environments passed eight fresh tests and an installed-image check. The second used an isolated copy. Shared checks verified 11,326 prior files by fingerprint. The historical broad suites and private Make receipts were reused.

Production Make invoked IDO once. The next dry run needed zero invocations. The original-assembly link, whole-image prediction, private build and installed ELF agree with no exclusions. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes in 720 owners stayed fixed. The 580 changed bytes comprise 578 bytes in the function and 2 symbol-size bytes. All seven image controls rejected unexpected changes.

The ELF SHA-256 is `428ee88cad9df178335d168a11000e7f82e7708b1c4fbf26b6120417dfcc191f`. The private evidence archive SHA-256 is `d9be5ab27fb01609010fc72699b9d00b937c568c7462b10fba1ee71fad69c34e`.

## Next step

The 601-word selector `func_1515D914` still differs at 589 words. All three helpers it calls now match. Four original sites call the selector. The current image preserves the instructions at `0x1502D1C4` and `0x15146494`. The sites at `0x150315D0` and `0x1510BCA4` differ.

First address the `func_1510B9D0` frame in [generated_138520.c](../../conker/src/game/generated_138520.c). The original allocates 0x98 bytes and the current build allocates 0xB8. [Note 986](986-game-light-selector-candidate-fitting-and-connected-frame-witness-20261005.md) records a case where this changes the light count. Repeat that connected test before adopting the selector. Neither the selector nor `func_1515E544` receives credit here.

The sampled PC-port scene file contains empty stubs for the packet builder, selector and transform. Which implementation the live host uses remains unverified. No host files, frozen Release artifacts or saves changed.
