# Game path heading turn - 2026-12-28

[turnActorTowardNextPathNode](../../conker/src/game_A28B0.c#L1014)
(func_15077F64) now emits all 68 instructions and 14 relocation bindings
directly from C. This removes the 42 guards and the inserted row copy from
[Note 2115](2115-game-path-heading-turn-callback-guarded-match-20261106.md).

The callback saves the decremented byte row before looking up the next
path node. Mode zero selects row 255. The heading query can change the
actor, so the store still reads the live pointer after the call. Keeping
the magnitude in a byte folds the high byte of the angular difference
into the range 0 through 128. An exact threshold tie skips the turn.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-path-heading-turn.py` from the
repository root in the configured Linux environment. It rejects any
remaining guards and checks a fresh compiler object against the production
object, linked instructions and US image. The frame remains 40 bytes and
the saved row stays at offset 0x1E.

- All 68 instructions were reached in 1,216 guest cases per image. Another
  272 cases per image exercised the heading and turn helpers, including
  provider mutations. The arctangent provider remains modeled.
- The original 29-word dispatcher window passed 144 cases per image,
  including opcode 0x9D and skipped packets. All 72 alias cases passed.
- SDK32 passed 1,310,720 cases per profile at -O0, -O2 and -O3 and rejected
  seven mutations at -O2. The alias check reports 819 distinct names.
  These tests do not cover live gameplay or hardware floating-point traps.
- All 209 other raw functions retained their bytes and bindings. Existing
  unrelated pointer diagnostics and duplicate Make recipes remain.
- The independent object and ELF matched the previous build byte for
  byte. Production preserved 1,475 object hashes, 20,292 symbols, map,
  binary and progress CSV. All 5,919 functions match without drift.
  The inventory retains 132 assembly entries. The complete 67,108,864-byte
  US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
