# HUD piece slide and fragment update - 2026-12-31

[updateHudPiecesAndFragments](../../conker/src/game_BC510.c#L73)
is the native alias for func_1508F0D4. Ending the speed clamp in its
own block lets IDO retain more of the retail floating-point register
allocation. Seven words now match directly and one equality comparison
needs its operands exchanged. The compact body matches 302 of 442 words,
up from 296. The remaining 140 guards include the piece scale schedule.

The adopted change affects 19 raw words and preserves all 85 relocation
sites. A private variant with 139 guards changed 75 words and moved
relocations in the growth loop. It remains outside production.

## Verification

- The 72-byte frame, 16 neighboring definitions, alternate HUD functions,
  sprite pool, data and read-only data passed comparison. The fitted
  object remained byte-identical.
- [The HUD tests](../../tools/tests/test_game_hud_pieces_1508f0d4.py)
  checked the direct payload hash, independent instruction schedule and
  single caller. All 512 guest traces matched retail. Native runs at
  -O0 and -O2 reproduced the 132,496-byte trace. Six source mutations
  changed the result. Helpers are modeled. No gameplay test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,505 guard-free functions and 741 guarded functions,
with 58,770 modifying guards and 2,673 checks. The project has 5,131
guard-free functions and 788 guarded functions, with 65,414 modifying
guards and 2,704 checks. No assembly classification changed.
