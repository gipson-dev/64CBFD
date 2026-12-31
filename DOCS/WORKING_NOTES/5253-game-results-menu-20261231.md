# Multiplayer results menu scheduling - 2026-12-31

[updateMultiplayerResultsMenu](../../conker/src/game/generated_20AE20.c#L2142)
(func_151E43DC) reuses a temporary across cue selection, winner counting,
message selection and the replay destination. An explicit block boundary
between character and team stores keeps the team store in the branch
delay slot without adding a jump. Words 26, 28, 55, 57, 60, 61, 62 and
457 now match directly. Direct matches rose from 428 to 436 of 511 words,
leaving 75 guards.

## Verification

- The 96-byte frame, 184 relocation sites, 57 neighboring definitions,
  data and read-only data were checked. The fitted object stayed identical.
- scripts/verify-multiplayer-results-menu.py checked the guard ledger,
  caller, replay branches, delay slot and retail bytes.
- [Guest tests](../../tools/tests/test_game_match_results.py) ran 85 replay
  and exit combinations and three cue cases on each of the raw and linked
  MIPS routines. Helpers were stubbed. No native menu or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,756 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,400 modifying
guards and 2,704 checks. No assembly classification changed.
