# Team setup occupancy loop

[updateTeamSetupMenu](../../conker/src/game/generated_20AE20.c#L1451)
(func_151E1744) clears the occupancy count and initializes the first
row for each team. The while loop increments the index after both stores.
IDO emits the byte store at word 124, the row store at 125 and the
occupancy pointer increment in the branch delay slot at 127. Those
three words were the only raw changes. The 720-word routine retains
121 modifying guards and one relocation-only guard.

## Verification

- [The team setup test](../../tools/tests/test_game_team_setup_151e1744.py)
  checks the production ledger and linked slot. It compared 640 retail
  and raw IDO cases with 16,755 calls and 707 covered instructions.
  The SDK32 fixture matched those results at -O0 and -O2. A changed
  column spacing failed the comparison as expected.
- The full native owner symbol check allows warnings for legacy calls,
  unused variables and comparisons in adjacent routines. The isolated
  team setup fixture keeps its strict flags.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5422-private.
