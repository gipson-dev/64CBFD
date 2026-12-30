# Game paired emitter schedule

[emitPairedActorEffect](../../conker/src/game/generated_128D70.c#L42) (func_150FB8C0) now emits 430 of 682 words directly. IDO folds a jump before the final aim ray component. The aim flag reload moves from word 216 to word 249. Retail loads it at word 252 in the branch delay slot.

Of the 252 remaining guards, 249 adjust temporary register allocation alone. The other three cover the final ray load, its store and the aim flag reload. Accounting for their order leaves 250 register differences across the function. All 73 relocation sites are unchanged.

## Verification

- The [paired emitter test](../../tools/tests/test_game_paired_emitter_150fb8c0.py) checks the four-word sequence at 249 through 252 before comparing temporary register roles across control flow. The ray store at sp+408 cannot overlap the aim flag at sp+451.
- Verified the call at 0x150FC6FC. The retail, raw and assembled guest streams agreed on calls, sampled arguments and the stack frame over 384 modeled cases each. The native SDK32 harness checked projection, emission and sprite selection in 384 cases at each of -O0, -O2 and -O3. The helpers were modeled. The separate PC port needs no scheduling change.
- The other eight raw functions were unchanged. The private object and ELF matched the baseline. Production retained all 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The US ROM retained 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
