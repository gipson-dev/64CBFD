# Game route control points - 2026-12-28

[buildRouteControlPoints](../../conker/src/game/generated_B3020.c#L1616)
(func_15088F30, ROM 0xB63E0 to 0xB652C exclusive) builds four control
points from the route IDs at record offsets 0x2B through 0x2E. An empty
slot produces (slot * 64, 0, 0). Each valid slot uses the first type-four
neighbor or the original point if none qualifies.

## Compiler recovery

The four-slot loop indexes the output arrays and advances the record
cursor together. Each candidate uses the type byte at offset 14 of its
16-byte row. The routine computes both signed deltas before writing X,
copies Y and reads the scale again for Z. Caching the scale across the
stores changes the result when an output overlaps the record.

The named empty value and byte comparisons recover the two remaining
branch operand orders. All 83 words and both relocations now match under
the existing IDO profile, including the 16-byte frame and saved S0/S1.
This retires all 83 ledger entries from Note 1565. The original difference
count was 56 because that recipe checked the entire function.

## Verification

Run python3 -B scripts/verify-route-control-points.py under WSL after building.

- Fresh raw IDO code and bindings match the original assembly and fitted
  object. Guest checks passed 1,650 cases including ten alias patterns,
  957 interrupted access prefixes and 198 rebased comparisons.
- All five direct Game call sites were checked. The complete caller at
  0x15088D58 passed 144 cases with a bounded arctangent provider. The
  other four sites in func_15087350 passed 576 bounded window checks.
  These do not cover the entire second caller or live gameplay.
- Native SDK32 passed 65,680 cases per profile at -O0 and -O2. Unsigned
  coordinates, narrowed deltas and stale scale mutations were rejected.
  Native naming verified 824 symbols.
- Only this function changed among 70 raw functions in each profile.
  Independent fitting and linking reproduced the previous object and ELF.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
