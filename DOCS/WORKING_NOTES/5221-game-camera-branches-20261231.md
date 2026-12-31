# Camera neighbor loop and waypoint dispatch ? 2026-12-31

[processCameraCommands](../../conker/src/game/generated_15BD90.c#L70)
(func_1512E8E0) now emits 1,233 of 1,352 words directly. The remaining
119 guards are unchanged. This follows [the command ID recovery](5220-game-camera-command-id-20261231.md).

Two IDO-only labels recover five instructions. advanceNeighbor puts
the index increment before the loop bound at words 209?210. The branch
delay slot advances the neighbor cursor on both paths. checkWaypointEvent
puts the event constant in the dispatch delay slot at word 465. Only
kind 5 stores it as argument five and prepares the camera argument at
words 466?467. The stack offsets and fallback behavior are unchanged.

## Verification

- IDO preserved the 216-byte frame and 87 relocations. Only those five
  raw words changed. The adjacent function, data and fitted object matched.
- Tools commit d39e160f checks the raw loop, waypoint dispatch, event
  call relocation and delay slot directly against the US build inputs.
  Native runs at -O0 and -O2 passed the 8,192-case camera fixture with
  mocked helpers. The [no-projection caveat](3329-game-camera-command-processing-match-20261218.md)
  remains. No live gameplay test ran.
- A separate Unicorn check exercised 1,280 loop cases and 256 command
  kinds on the two changed blocks. It verified the branch destinations,
  increments, argument registers and stack write. The event call was
  redirected to a stop address so the check could inspect its arguments.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger float and assembly retention passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game retains 59,031 modifying guards and 2,673 checks. The project
retains 65,675 modifying guards and 2,704 checks.
