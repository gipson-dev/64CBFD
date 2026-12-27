# Game counter-gated effect preset

[emitCounterGatedPreset](../../conker/src/game/generated_19A8B0.c#L666) (`func_1516EED4`) now emits all 84 instructions and three relocation sites directly. This retires the 38 guards from [Note 1402](1402-counter-preset-guarded-match-20261015.md), including the omitted slot reload. The frame remains 208 bytes.

The owner already declares D_800DD2A0 as a four-byte array. Direct subscripts let IDO reuse the slot register in the branch delay. The signed slot and threshold comparisons, unsigned counter load, low flag byte and full context word are preserved. The caller in game_981E0.c supplies the byte player index. Clearing the counter before the 49-word factory call consumes it even when allocation fails.

## Verification

- Run `python3 -B scripts/verify-counter-preset.py` after building. It compares fresh IDO code and relocations with production, then checks the bound body against the ELF and US reference at ROM offset 0x19C384.
- Private and installed runs each covered all 84 words across 3,240 guest cases and 138 fault prefixes. The 128 connected cases included 85 rejections, 10 null allocations and 33 registrations. The lower heap and registration providers remain modeled.
- Native 32-bit checks passed 40,960 cases each at -O0 and -O2. The harness maps the array base to a point within a larger buffer for signed-index probes and uses the historical parameter names for its ten negative controls. All ten failed as intended. Negative indices are outside the production C array domain. No hardware or gameplay test was run.
- Focused Make preserved the complete 30-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,093 guard rows remain across 1,004 Game, 57 Init and one Debugger function.
