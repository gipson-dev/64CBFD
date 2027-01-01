# Actor initialization and player-index scheduling

[initializeActorFromSpawnRecord](../../conker/src/game/generated_AEB40.c#L492)
(func_15082A44) now emits 464 of 538 retail words directly, up from 460 in
[Note 3311](3311-game-spawn-record-init-match-20261218.md). An IDO-only
label after the slot override lets the compiler schedule the constant
before the player-index test. Only +0x36C, +0x380, +0x384 and +0x388
changed. All 68 bindings and the 104-byte frame remain unchanged.
The current base and paired profiles each retained 29 other functions.

The [spawn verifier](../../scripts/verify-spawn-record-init.py) checks the
four direct words, all 74 remaining guards, the linked slot and all eight
direct calls with their delay slots. The private guest harness compared
the previous and new raw routines and the fitted routine with retail
across 256 cases. Each stream reached 534 positions including all four
recovered words. The [i386 fixture](../../tools/tests/test_game_spawn_record_init.py)
matched 346,312 output bytes over 256 cases at -O2. Private -O0 and -O3
runs matched the same digest. Helpers were modeled. No live gameplay or
64-bit host test ran.

All 1,475 production objects, ELF, binary, map and progress matched 4e987b00d.
The 67,108,864-byte US ROM retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
