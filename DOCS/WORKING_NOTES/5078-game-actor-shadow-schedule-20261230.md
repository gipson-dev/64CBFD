# Game actor shadow schedule

[drawActorShadows](../../conker/src/game/generated_1B1600.c#L775)
is `func_15186794`. The primary view projects actor shadows, clips geometry
and batches triangle fans into display commands. See [3591](3591-game-actor-shadow-pass-match-20261220.md)
for the caller and original recovery.

## Compiler changes

Explicit boolean comparisons on the actor ID and vertex budget change
the lifetime of the temporary registers. IDO folds the jump to the start
of projection. The pass-count address pair moves from words 231 and 235
to 236 and 237. Both raw objects have 98 relocations with the same targets.
The padded function has 100 relocations.

After binding, 232 of 711 words now match directly, up from 217.
The ledger removes 31 sites and adds 15 for a net reduction of 16.
Guard counts include relocation changes. The frame remains 312 bytes.

## Evidence

- The [regression](../../tools/tests/test_game_shadow_pass_15186794.py)
  derives every row from the compiler output, including the actor ID
  comparison and register rotations. It checks the retail caller, fitted
  object, linked slot and the 232 direct matches.
- All 272 MIPS cases agree with retail, covering 700 retail instructions.
  The native fixture compares normalized display commands and state at
  -O0, -O2 and -O3. Changing the viewport shift, ID exception or either
  budget comparison fails replay. Helpers are simulated.
- The main and paired profiles preserved all 30 other functions within
  their source unit. The alternate rotation object supplies another
  function in the 32-function padded owner. The padded object and private
  ELF matched the baseline.
- Focused Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. The complete US ROM retained SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
- No PC port or Release files changed. Live gameplay remains untested.
