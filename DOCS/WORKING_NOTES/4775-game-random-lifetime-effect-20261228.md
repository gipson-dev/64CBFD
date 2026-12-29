# Game random lifetime effect - 2026-12-28

[spawnRandomLifetimeEffect](../../conker/src/game/generated_185560.c#L1309)
(func_1515AA84) now matches all 65 words and three call relocations directly
with the retail 128-byte frame. This retires all 19 guards from
[Note 2071](2071-game-extended-random-payload-callback-guarded-match-20261104.md).

The callback snapshots the position, scalar and 40 bytes of owner state
before calling the random number provider. It reads the lifetime range
and routing bytes afterwards. Subtracting the negative offset in the
target address type makes IDO form the range base at owner + 0x80 once.
Passing the signed halfword lifetime directly eliminates a temporary.
The 60-byte copy remains conditional on successful creation.

## Verification

The [installed verifier](../../scripts/verify-random-lifetime-effect.py)
checks the fresh object, fitted object, guard ledger, linked ELF, US image
and dispatch window. Guest checks passed 1,424 cases and two callback
scenarios. They cover 64 of 65 words, excluding the zero-divisor trap.
The SDK32 suite passed 8,192 cases per profile at O0, O2 and O3.
All 11 negative controls now require an explicit mismatch exit. The old
range mutation could trap when the minimum was -1. The replacement changes
the divisor by one without trapping on the fixture inputs. Both historical
and current source passed. External services were modeled.

The pool verifier accepts both known owner profiles and rejected a mutated
object. All 35 other raw definitions retained their bytes and references.
Independent fitting and linking preserved the object and ELF. Production
verified 1,475 objects, 20,292 symbols, 839 native names, 132 retained
assembly entries and 5,919 linked matches. The complete 67,108,864-byte
US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
