# Sequence fade scheduling - 2026-12-31

[finishSequenceGroup](../../conker/src/game/generated_49D30.c#L805)
is the native alias for func_1501E81C. It ends an active group and may
start a requested successor. IDO-only labels replace two jumps to the
immediately following statement. Separating the fade flag test from
argument setup recovers words 108 through 110. Direct output increased
from 115 to 118 of 127 words with the same 72-byte frame and 62 relocation
sites. The nine remaining guards cover successor scene selection.

## Verification

- The [sequence verifier](../../scripts/verify-sequence-completion.py)
  with --dataflow covered all 127 words in both streams across 26 paths.
  As in [Note 5063](5063-game-sequence-completion-schedule-20261230.md),
  a callback changing a different requested scene to 0x25 can expose
  an undefined saved scene. Four paths have binary evidence only.
- The ordinary guest replay passed 1,408 cases per stream, with 864
  additional caller cases and 12 branch skips. The typed native replay
  passed 12,672 calls across -O0, -O2 LTO and -O3 LTO. Providers were
  modeled. No hardware, gameplay or host-port behavior was tested.
- All 55 other functions remained unchanged under each of the three
  compiler profiles. Production preserved all 1,475 object hashes,
  ELF, map, binary and progress CSV. All 5,919 linked functions match
  with zero drift. The ledger has 66,606 modifying rows and 2,704 checks.
  The complete 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
