# Game linked actor position direct

[updateLinkedActorPosition](../../conker/src/game/generated_DE5A0.c#L155) is slot 11 in D_80086014. The native name describes the callback. The US build keeps func_150B17DC.

Declaring the index before the linked actor pointer restores the selector's output address at sp+0x3C in the 64-byte frame. A floating-point phase local holds the unsigned tick conversion and the scaled sine argument. This gives IDO the retail register allocation throughout the rest of the function. It removes the stack adjustment and 32 floating-point register changes from [Note 2929](2929-game-linked-actor-position-match-20261207.md).

## Verification

After building US, run `python3 -B scripts/verify-linked-actor-position.py`. It checks the compiler output against the fitted object, all 16 bindings, the selector slot, callback pointer, linked code and retail bytes. All 129 words match without guards.

The linked actor replay passed 2,076 guest cases including 208 with the original selector. The caller suite ran 432 executions across 36 configurations. Guest coverage reached 125 words. A duplicate load and the three words of the unsigned conversion's negative arm are unreachable. All four match statically.

Each native LTO profile at O0, O2 and O3 passed 1,956 cases. Six negative controls were rejected. A separate SDK32 compile of the current owner verified the exported updateLinkedActorPosition symbol. No hardware or gameplay run was performed.

All four neighbors and 1,475 production object hashes were unchanged. Private and production links reproduced the baseline ELF. The production map, binary and progress CSV were unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The recount has 5,073 direct matches and 846 guarded functions. Game has 68,669 guard rows. The project has 72,863 modifying rows and 2,851 checks.
