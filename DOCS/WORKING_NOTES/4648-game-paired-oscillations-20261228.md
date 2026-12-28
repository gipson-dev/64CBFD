# Paired oscillations direct match - 2026-12-28

[emitPairedOscillations](../../conker/src/game/paired_oscillations.c#L21) (func_1515AB88) now emits all 257 words with no word patches. It keeps the 272-byte frame, 24 relocation sites and one zero alignment word. [Note 4565](4565-game-paired-oscillations-20261227.md) recovered the option-bit schedule but still required six guards for the three float constants.

## Literal placement

The separate translation unit starts its pool at D_800A6414. IDO references offsets 0, 4 and 8 directly. The linked addresses and values match the US image. The original 36 functions retain their raw words and bindings. Shared record layouts moved to [oscillation.h](../../conker/include/game/oscillation.h).

The [tools checker](https://github.com/gipson-dev/64CBFD-Tools/blob/872e05ff9cfba3fad8c6cebf7a8fc1a4c21cba89/check_record_display_list_renderer_151582c8_pool.py) validates both objects against the original 37-function relocation inventory. Make requires both pools. The combined historical input still passes. Missing, unexpected and incorrectly based emitter inputs fail.

## Verification

- [verify-paired-oscillations.py](../../scripts/verify-paired-oscillations.py) checks the direct linked function and the three literals against retail. It rejected mutations to text, each float, padding and relocations. All 324 guest cases and connected dispatcher checks passed. The allocator is modeled.
- The SDK32 harness passed 981 executions across -O0, -O2 and -O3 and rejected three source mutations. The timer, owner effect, record texture and selection event verifiers passed.
- The production build matched the independent link prediction. The changed object now uses one base symbol plus addends. The other 1,474 objects were identical. Of 20,292 ELF symbols, D_800A641C and D_800AB7BC exchanged order only. Symbol contents, all other ELF sections, map, binary and progress CSV are unchanged. Four unrelated pointer warnings and duplicate Make recipes remain.
- All 5,919 linked functions match without drift. The inventory retained 132 assembly entries. Independent reproduction matched all 67,108,864 US ROM bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No hardware or gameplay tests were run.

The ledger now contains 82,514 rows across 961 functions (905 Game, 55 Init and one Debugger). There are 4,958 guard-free C functions.

## Open compiler searches

The last Debugger routine drawDebuggerFloat still requires five guards. Private trials with named mask and magnitude variables, register declarations and alternative conditional forms did not recover the retail v1 raw bits and v0 mask reuse. Preserve the unsigned shift for signed zero. The two indexed table readers func_15088270 and func_150882B0 also remain guarded. Precomputing the stride for the first reader recovered the branch delay but lost the entry index copy.
