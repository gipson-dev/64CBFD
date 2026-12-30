# Record state and viewer updates

[advanceRecordStatesAndUpdateViews](../../conker/src/game/generated_CDE80.c#L73)
advances record classes 2 and 7, processes the class 4 countdown and
publishes eligible class 4 and class 0 records to viewers. The [frame
caller](../../conker/src/game_45B80.c#L300) and [second caller](../../conker/src/game/generated_156160.c#L177)
both pass the original unused argument.

IDO folds the label after computing the view address. It now keeps
the outer record index in s6 and the constant 2 in s5. Seven old sites
retired and two viewer-loop sites changed, leaving 55 guards across
209 words with a 64-byte frame and 25 relocation entries. An alternative
that read field18 after enabling the view was discarded because the
source and destination can overlap.

Run `python3 -B scripts/verify-record-state.py --replay` from the
repository root with the US build. The [verifier](../../scripts/verify-record-state.py)
derives the register changes, count address placement, loop updates
and taken-branch delay load from the compiler output. It compares the
linked slot and both caller windows with the US binary.

The [record-state tests](2179-game-record-state-match-20261108.md)
covered 571 guest cases, 207 reachable words, two unreachable words,
both original callers, the SDK argument consumer and 353 access cuts.
Native 32-bit tests passed 372 cases each at -O0, -O2 and -O3. All
12 negative controls were detected. Both compiler profiles preserved
the other 27 functions.

The padded owner, all 1,475 object hashes, ELF, map, binary and progress
matched the baseline. The production recount found 5,919/5,919 exact
and no drift. The 67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
