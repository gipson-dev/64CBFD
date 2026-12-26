# Actor spin and resource pair update directly from C

[Note 2222](2222-game-actor-spin-position-resource-match-20261109.md) documents func_150DE458, now named updateActorSpinAndQueueResources for native builds. D_80090204 holds two IDs per variant. Declaring the second dimension explicitly lets IDO select the row directly. It preserves the initial variant selection while reading each ID at the time of its lookup, even when a callback mutates the second ID.

All 160 words and six relocation sites match without the previous seven register guards. The 104-byte frame, motion calculations, callback signature and segment pairs remain unchanged. The other eight functions preserved their raw words and relocations. Independent padding and assembly reproduced the fitted object byte for byte.

Run python3 -B scripts/verify-game-actor-spin.py in WSL after linking. The verifier assembles the reference slot, compiles the current owner and compares both with the fitted object, linked image and ROM. Execution covered 976 cases per stream with 156 reachable words, 131 fault prefixes, 18 rebase cases and 96 connected resource cases. Both the 162-word loader and 19-word queue helper now match retail. The earlier note describes the historical loader mismatch.

The installer executed all 22 words. Both indirect call windows passed 48 cases in total with four return-value poisons. The paired table and historical flat table native fixtures each passed 976 cases at -O0, -O2 and -O3 with UBSan, strict aliasing and 14 negative controls per profile. Tests cover resident resources and bounded caller windows. No complete parent, allocation, decompression or live gameplay run is claimed.

Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,441 guard rows remain across 1,208 functions, including 1,147 Game, 59 Init and two Debugger routines.
