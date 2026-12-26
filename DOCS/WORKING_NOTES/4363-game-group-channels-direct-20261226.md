# Game group actor channel normalization directly from C

[Note 1870](1870-group-actor-channel-normalization-match-20261030.md) documented the guarded match for func_1501E73C. Its native name is normalizeGroupActorChannels.

The indexed scan uses eight-byte records and processes type 2 only. A missing actor skips that record. Each channel at or above 10 is cleared together with its paired byte before the refresh callback. Reading the group count and table on each iteration preserves callback mutations. This loop shape lets IDO schedule the table address and index setup without the five opening guards.

- The raw slot matches all 56 words and six relocation sites. The other 56 functions kept their bytes and relocations under both compiler profiles.
- Under WSL, `python3 -B scripts/verify-game-group-channels.py` checks fresh IDO output, the fitted object, a separate link, the production ELF and retail. All 2,692 guest cases passed with every instruction visited across the suite. The six-word caller window at 0x1501E8C0 matched retail and passed 384 cases.
- Native32 tests passed 328,192 cases per profile at -O0, -O2 and -O3 with UBSan. All 13 negative controls were rejected, including stale table and count reads. These are modeled callback tests. No live gameplay or full caller execution was performed.

Independent padding and assembly reproduced the full fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate Make recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,050 guard rows remain across 1,181 functions, including 1,123 Game, 57 Init and one Debugger function.
