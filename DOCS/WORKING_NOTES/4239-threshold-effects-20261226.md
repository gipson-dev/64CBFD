# Threshold effect callbacks

Two adjacent callbacks in `generated_1D43B0.c` now compile directly to the retail instructions.

| Callback | Words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| `updateThresholdEffectFlags` (`func_151A77C0`) | 47 | 2 | 26 |
| `updateThresholdEffectIntensity` (`func_151A787C`) | 35 | 2 | 16 |

The callbacks share six signed halfwords at offset 0x50. The named fields recover the multiply operand order. Limiting the signed 16-bit growth step to the two axis updates lets IDO reload the timer after both stores. Only the first callback checks the activation threshold and sets the flags. The second always updates intensity. See [Note 1358](1358-game-actor-threshold-flags-guarded-match-20261014.md) and [Note 686](686-game-threshold-intensity-updater-match-20261002.md) for the earlier guarded versions.

## Verification

- `python3 -B scripts/verify-threshold-effects.py` checks the retail, raw, padded and linked code, plus the two table entries at ROM 0x2314D8 and 0x2314DC. Each callback ran 640 guest cases per stream, reaching every word.
- Each passed 40 clock overlap cases. The first passed 744 fault prefixes and the second passed 552. When the clock overlaps offset 0x3F, its low byte reflects the earlier fade store. The reference model reads the updated bytes in retail order.
- The native 32-bit harness ran all 65,536 signed timer values for both functions at -O0, -O2 and -O3. Five negative controls failed as expected at -O2.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,989 of 5,246 direct matches (76.04%). Overall, 4,591 of 5,919 match directly (77.56%). The remaining 1,328 guarded functions use 93,265 rows.
