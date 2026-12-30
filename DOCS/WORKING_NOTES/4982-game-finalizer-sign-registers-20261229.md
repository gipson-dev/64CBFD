# Game finalizer sign registers

[finalizeActorCommands](../../conker/src/game/generated_61D10.c#L71)
(`func_15034860`) clamps the secondary channel to zero when the
signed step takes its value below zero. Comparing the sign test
explicitly with zero improves IDO register allocation. The function
retains its 405 words, 72-byte frame and 25 relocations. See
[Note 4859](4859-game-actor-command-finalizer-20261229.md) for the
previous schedule.

## Verification

Run `python3 scripts/verify-actor-command-finalizer.py`. The updated
raw fingerprint and 61 guard rows were checked against a fresh IDO
compile, the padded owner and the linked retail slot.

- The field suite passed 15,288 cases and visited 387 of 405 retail
  words. Another 385 selector and alias cases and 200 runs through
  the 119-word caller passed. Public write order, cursor and calls
  matched. Lookup and random providers are modeled. This does not
  establish private stack identity, hardware fault behavior or gameplay.
- Native 32-bit O0, O2 and O3 passed 4,096 vectors each.
- The private padded owner with nine neighbors and the independent
  ELF matched the baseline. Production preserved all 1,475 object
  hashes, ELF, map, binary and progress.
- The 845 guarded functions use 71,997 modifying and 2,851 check-only
  rows. All 5,919 converted functions match without drift. The complete
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
