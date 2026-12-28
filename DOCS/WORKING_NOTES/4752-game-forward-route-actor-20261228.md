# Game forward route actor - 2026-12-28

[selectForwardRouteActor](../../conker/src/game/generated_B3020.c#L1184)
(func_150883B0, ROM 0xB5860 to 0xB5A0C exclusive) selects the nearest
actor with a strictly positive projection below the current limit.
It filters by the starting record's tag when nonzero and keeps the first
candidate on ties. The value and tag writes precede the actor ID reload
because either output can overlap a record.

## Compiler recovery

Indexing the actor table directly with the signed record ID and a
0x32C-byte stride resolved the final register swap. The existing IDO
profile now emits all 107 words with a 32-byte frame and ten matching
relocation bindings. This retires the 37 guards from Note 1541.

## Verification

Run python3 -B scripts/verify-forward-route-actor.py after building.

- 1,040 guest cases cover all count bytes, signed IDs and eight output
  aliases. Native 32-bit checks cover 5,328 valid cases per profile at
  -O0 and -O2. Negative IDs are guest-only.
- Nine independent links across three layouts cover 270 comparisons.
  The retained func_150538CC caller passed 36 bounded windows.
  Checks also covered 740 fault prefixes, 12 guest controls and six native controls.
- Both profiles changed only this function among 70 raw functions.
  Independent fitting and linking reproduced the previous object and ELF.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
