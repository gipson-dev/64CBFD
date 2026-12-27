# Actor channels and packed scalar

Two Game functions now compile directly with the existing IDO flags. All six scheduling rows were removed. Grouping related initializers changed IDO scheduling even though the expressions were unchanged. The fixed-span loop from note 4449 still needs its 17 guards.

## Actor category flags

[updateActorCategoryFlags](../../conker/src/game/generated_64120.c#L1278) initializes the channel pointer and index together in the for loop. The compiler now loads the channel level before clearing the index. All 130 words and eight relocations match directly.

Run PYTHONPATH=. python3 -B scripts/verify-actor-category-flags.py under WSL. The replay passed 2,408 cases including 134 caller cases. It visited all 11 words of the caller window and 126 of 130 actor words. Native SDK32 builds passed 64 cases each at -O0, -O2 and -O3, and rejected three mutations.

## Packed scalar

[updateClampedPackedScalar](../../conker/src/game/generated_142560.c#L432) groups the signed divisor and increment in one declaration and both signed limits in another. IDO now schedules the four extraction shifts in retail order. All 60 words and both relocations match directly.

Run PYTHONPATH=. python3 -B scripts/verify-packed-scalar.py with tools commit 9696ba47. The oracle covered all four signed bytes, five alias layouts, 38 fault cuts and 59 of 60 words across 2,843 cases. Note 2181 describes the unreachable duplicate conversion. All 36 caller cases and the 22-word installer window passed. Native SDK32 passed 2,510 cases per optimization profile with trapping UBSan and rejected twelve mutations.

## Baseline

Both private objects matched production byte for byte. The private link and targeted Make rebuild preserved all 1,475 object hashes, ELF, map, decompressed image and progress CSV. All 5,919 linked C functions match without drift. The inventory retained 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate recipe warnings remain. Tests cover bounded callers and modeled floating-point behavior. No gameplay or hardware tests ran.

88,846 guard rows remain across 1,051 Game functions, 57 Init functions and one Debugger function.
