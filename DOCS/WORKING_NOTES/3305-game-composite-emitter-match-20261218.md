# 3305 — Composite effect emitter

The owner `conker/src/game_1897A0.c` now implements `void func_1515D130(struct260 *owner)`. The creator `func_1515D088` accepts selectors 0 and 1, registers callback 17 through `func_151491F4` and copies the payload to offset 0x28. The dispatcher `func_15149264` uses the signed byte at 0x11 to index `D_8008A4E8`. Slot 17 at 0x8008A52C holds 0x1515D130. The selector follows the pointer and float in the payload, so native fixtures use the native pointer width.

The profile table at 0x800A64A0 has a 64-byte stride. Each tick adds a randomized rate. Only amounts strictly greater than one emit a packet. Each emission consumes two integer samples, projects an offset using the source radius, adds the three signed source coordinates and calls `func_15152B38` before subtracting one unit.

All 193 executable words match directly with a 216-byte frame. The padder preserves 12 bytes of terminal alignment. Seven relocations agree across five link layouts. No word guards changed. All seven other functions in the owner retained their compiled instructions and relocations.

The retail instruction simulation covered all 193 instructions across 768 cases using modeled helpers. Native GCC at -O0, -O2 and -O3 with undefined-behavior traps reproduced accumulator values, random sample counts, channel arguments and all defined packet bytes, excluding padding. The regression test exercises equality, fractional carry, repeated emission and both profiles. Gameplay remains unverified.

The independent prediction, private Make and production ELF share SHA-256 `467a54a42ae47f1efeed7154b353df2d3199d3b00abfd09385d7eb5c2d7efba7`. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol table entries moved.
