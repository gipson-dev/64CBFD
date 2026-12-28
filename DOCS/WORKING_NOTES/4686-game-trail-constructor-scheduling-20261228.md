# Game trail constructor scheduling - 2026-12-28

[createTableDrivenTrailEffect](../../conker/src/game_2062D0.c#L737) (func_151DA6F8) emits 115 of 144 words and all ten relocations directly. This retires 32 of the 61 guards in [Note 2056](2056-game-table-driven-effect-constructor-guarded-match-20261103.md).

The two table contributions set bits 0x20 and 0x80. The fixed bits are 0x48. Their maximum combined value is 0xE8, so keeping the intermediate in a signed 32-bit local until the byte store preserves every value. The optional opaque bits are still applied to the descriptor afterward. Reordering locals restores the render record at sp+0x54 and preserves the 208-byte frame. The 18 arguments are unchanged.

The compiler now emits the retail table references at +0x094 and +0x0F4. The remaining guards cover 24 payload and render setup words and five words around the result check and copy. No new guard sites were added.

## Verification

- Run `python3 -B scripts/verify-trail-constructor-scheduling.py` with the production build and US image. The verifier uses the installed C body, checks the remaining preimages and verifies raw and fitted relocations.
- All 144 words executed in 1,040 guest cases. Another 128 cases reached the full 70-word retail helper and 11-word memcpy across success and failure paths. The allocation core was modeled. The native 32-bit tests passed 4,096 cases each at -O0, -O2 and -O3. All 12 compiled negative controls were rejected. Gameplay and hardware were not tested.
- The five call sites in Note 2056 retain the retail JAL instruction 0x0D4769BE in the ELF and ROM. The 61 other raw functions in this file retained their bytes and relocations versus f259d82f7. All 763 native aliases are distinct. Existing duplicate Make recipes and the native return warning in func_1519E8F8 remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
