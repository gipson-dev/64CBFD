# Game cash label fade - 2026-12-28

[drawAttachedCashLabel](../../conker/src/game/generated_203E20.c#L289)
(func_151D7000) now emits all 51 words and six bindings directly.
This removes the last guard at +0x58 from [Note 4720](4720-game-cash-label-fade-20261228.md).

Both the fade rate and lifetime come from signed halfwords. Expressing
the product as an unsigned word operation with a direct lifetime read
gives IDO the retail MULTU a0, t0. IDO reuses the lifetime already in
a0. The signed low halfword determines the clamp, and the color helper
uses the low byte. The 40-byte frame and halfword spill are unchanged.

## Verification

Run python3 -B scripts/verify-cash-label-fade.py in WSL after building.

- The regression requires direct equality of the raw and fitted function,
  an empty guard list and an independent link against the retail bytes.
  It passed 1,080 guest and 38 caller cases. The duplicate lifetime load
  at +0x38 remains unreachable. All 35 caller words were exercised.
- Native 32-bit tests passed 76,336 cases per profile at -O0, -O2 and -O3
  with nine negative controls each. These tests model the rendering helpers.
- Only this callback changed among seven raw functions in the source file.
  Independent fitting and linking reproduced the previous object and ELF.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
