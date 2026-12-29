# Game number popup schedule

[createNumberPopup](../../conker/src/game/generated_1E73B0.c#L2453) (func_151BF340) now emits 238 of 311 words directly, up from 229 before this change. [Note 2877](2877-game-number-popup-match-20261204.md) describes the original recovery.

Reorder independent model fields and snapshot the position before the scale. Both reads still precede model creation. IDO now matches eleven more positions and needs guards at two new positions, words 147 and 148. The function retains 73 guards, its 376-byte frame and all 20 relocation bindings. The other 55 raw functions were unchanged.

The [regression](../../scripts/verify-number-popup.py) verifies both linked calls and delay slots, the raw and fitted guard words and relocations, and the linked body against the US image. The private guest comparison ran 1,158 cases and 12 negative-index cases across retail, raw and fitted code. It covered 307 words, excluding four unreachable divide checks and traps. Native tests passed 1,344 cases per profile at -O0, -O2, -O3 and with LTO. The harness rejected eight mutations. It models providers and masks copied uninitialized padding. Native negative indices and hardware traps remain unverified.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
