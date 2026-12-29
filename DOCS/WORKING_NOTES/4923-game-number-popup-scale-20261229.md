# Game number popup scale

[createNumberPopup](../../conker/src/game/generated_1E73B0.c#L2406) (func_151BF340) now emits 261 of 311 words directly, up from 238 in [Note 4899](4899-game-number-popup-schedule-20261229.md). The frame remains 376 bytes and all 20 bindings are preserved.

The IDO scale literal 0.30100003f binds to D_800AA914 and recovers words 144?160. Native code retains the runtime scale read so the provider tests can vary it. Moving the two zero byte stores ahead of the glyph fields at offsets 0x30?0x3C recovers words 245?250. No new guards were introduced.

The popup's remaining guards move relocations. The build therefore keeps it in the primary object and compiles the already direct [bound quad updater](../../conker/src/game/bound_quad.c#L10) separately, with its own literal at D_800AA8A4. Both units share the [quad layout](../../conker/include/game/bound_quad.h). The pool checks rejected a one-bit error in either constant. All 55 other functions retained their raw payloads and relocation entries, including the moved updater.

The [popup check](../../scripts/verify-number-popup.py) verifies both callers, all 50 guards, the recovered ranges and the linked slot. Retail, raw and fitted guest code agreed on 1,158 cases and 12 negative-index cases, reaching 307 words. Native tests passed 1,344 cases per profile at -O0, -O2, -O3 and with LTO. All eight mutations were rejected. Native negative indices, hardware traps and live gameplay remain untested.

The private object and ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. All 67,108,864 US ROM bytes matched with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The host port retains both retail entries.
