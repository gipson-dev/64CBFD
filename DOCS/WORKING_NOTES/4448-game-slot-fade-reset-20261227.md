# Three-slot fade reset

[resetSlotFadesAndInitObjectF6](../../conker/src/game_3D9A0.c#L8) (func_150104F0) now emits 18 instructions and five relocations directly. This removes the six guards recorded in note 141.

The callback table at decompressed US image offset 0x22788C contains the entry address. The renderer in generated_10CD70.c uses D_800D9950 as three per-slot fade bytes. Chaining all three assignments keeps the shared zero in v0 and the base in v1. IDO schedules byte stores in retail order 1, 0, 2 before calling func_151149AC with 0xF6. The returned object receives 2.0f at +0x7C before the global flag clears.

## Verification

Run PYTHONPATH=. python3 -B scripts/verify-slot-fade-reset.py under WSL with Unicorn installed.

- Fresh IDO output matches the production function and its relocations. All 72 linked bytes match the US image. The MIPS harness checked ordered stores, call argument, stack and return for 256 cases with a modeled lookup.
- The native harness checked 256 cases each at -O0, -O2 and -O3, including changes made by the lookup and neighboring fields. Four mutations failed as expected.
- All 1,475 object hashes stayed fixed. The private link and production ELF match the previous ELF exactly. The map, progress CSV and decompressed image stayed identical. Existing Make recipe warnings and pointer diagnostics at the neighboring func_15149130 call remain.
- All 5,919 linked C functions match with zero drift. All 132 assembly slots remain. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or hardware tests ran.

The remaining 88,876 guard rows cover 1,053 Game, 57 Init and one Debugger function.
