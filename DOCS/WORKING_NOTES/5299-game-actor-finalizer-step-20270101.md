# Actor command finalizer step scheduling

[finalizeActorCommands](../../conker/src/game/generated_61D10.c#L71)
continues [Note 4990](4990-game-finalizer-tracker-scheduling-20261229.md).
An IDO-only label separates signed step selection from accumulator update.
Ten words change temporary registers. Offsets 0x5B0, 0x5D4, 0x608 and
0x614 now match directly. The countdown uses t5 in place of t6 at
0x62C and 0x634, adding two guards. Direct words rise from 352 to
354 of 405. The 72-byte frame, 25 relocation bindings and nine
neighbor functions remain unchanged.

scripts/verify-actor-command-finalizer.py checks the register changes,
51 remaining guards and linked slot. Replay covered 15,288 guest cases,
385 selector and alias cases, 200 connected parent cases and 4,096
native cases per optimization level (-O0, -O2, -O3) with modeled helpers.

Production checks in conker/build/asm-5303-private matched all 1,475
objects, ELF, binary, map and progress against 1bbc446bd.
The 67,108,864-byte US ROM retains SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
