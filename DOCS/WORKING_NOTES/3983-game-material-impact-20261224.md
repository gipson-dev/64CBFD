# Material impact effects - 2026-12-24

Converted `func_151D3480` in `conker/src/game/generated_200930.c`. The direct calls at 0x1506A824 and 0x1506A9F0 in func_1506A79C and func_1506A968 use material 0 or 1 and request a trace. The call at 0x15082054 in func_15081E78 passes an existing 18-byte surface and a weapon-dependent material. Each caller uses slot 255 and context 1.

The switch table at 0x800AB170 contains six internal branches. Materials 0 through 5 select 52, 77, 87, 88, 12 and 0 respectively. Zero skips the point effect. Values above five return before any helper call. The random bit or an absent surface mark selects scatter. The other path copies motion parameters to offset 0x170 only when allocation succeeds. The final surface mark requires both a hit and a successful surface test.

## Verification

- Run `python3 -B scripts/verify-151d3480-impact.py` with IDO and Unicorn. All 2,048 comparisons passed before guards, 512 direct and 512 through each original caller. The harness checks the six emitted switch offsets, callback arguments, effect packets, and copied motion. It requires success and failure coverage for tracing, normalization and allocation. A reversed scatter condition failed at direct case 4 during development. Controlled helpers leave gameplay and audiovisual behavior untested.
- Private 32-bit native tests passed 28 combinations at each of -O0 and -O2. Mutations of the scatter decision and material ID both failed at each level.
- IDO emitted 563 words, a 448-byte frame and 71 relocations. The 23 guards bind the switch table, schedule the trace-failure surface ID reload and reorder independent burst stores and constants. The result covers the entire 564-word slot. Keeping the definition after the other routines preserves the existing floating constant at compact rodata offset zero for func_151D4794.
- Production Make rebuilt one owner. All 1,475 object hashes, ELF, map, binary and 189,088 protected data bytes were unchanged. All 5,913 converted functions match after linking. The guard table contains 96,985 rows and 4,111 C functions remain guard-free.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The audit covers all 541 original slots. The remaining 138 assembly routines occupy 80,552 bytes.

Two Game frames remain for ABI review. Check the entry reference at 0x8008608C for func_150ED748 and the interior targets for func_15000AD0. No host-port changes.
