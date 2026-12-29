# Game matrix history index

[drawActorMatrixHistory](../../conker/src/game/generated_1B5CC0.c#L467) captures the unsigned byte stride in a 32-bit local before asking for the matrix count. The page times matrix count and the running draw index now share one unsigned local. The offset calculation still wraps at 32 bits. The callback restores the actor flags after walking the history.

The [original match](2829-game-actor-matrix-history-draw-match-20261202.md) used 68 guards. IDO now emits 52 of 108 words directly. The remaining 56 guards are a strict subset of the previously guarded offsets. The frame stays at 144 bytes and the escaped output remains at incoming SP minus 44.

## Verification

- Adapted the earlier symbolic comparison to the new raw loop registers. Opacity uses s1, the iteration counter uses s2 and the matrix index uses s0. Five entry paths and two loop paths passed at four symbol layouts. All 108 raw words and all 107 reachable original words were covered. Sixteen independent GNU links checked raw and fitted relocations across eight layouts.
- Both padding tools reproduced the target. The guest replay covered 1,974 cases across four streams, 144 executions through the original caller and 279 fault-prefix executions for the retail and padded streams. The raw comparison permits reordered ordinary reads and private frame differences.
- The native SDK32 fixture ran 1,629 cases at each of GCC -O0, -O2 and -O3 with trapping UBSan. All eight faulty variants were detected. The replay used current objects and the renamed matrix index in the stride and increment controls. The historical packet was left untouched.
- The [current verifier](../../scripts/verify-actor-matrix-history.py) checks the qualified compiler output, twelve relocation sites, ledger, linked slot and callback table. All 14 neighboring functions remained unchanged. Focused Make preserved 1,475 object hashes, ELF, map, binary and progress.
- The linked recount remains 5,919/5,919 with zero drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. There are 75,645 guard rows overall and 68,600 in Game. Guarded functions remain at 846.
