# Threshold record callbacks

The first two slots of `D_80089760` now compile directly to the retail code in `generated_1D0840.c`.

| Callback | Words | Relocations | Guards removed |
| --- | ---: | ---: | ---: |
| `advanceThresholdEffect` (`func_151A483C`) | 49 | 2 | 11 |
| `updateThresholdEffectOutputs` (`func_151A4900`) | 39 | 2 | 11 |

Both routines use the same 0xB4-byte record. Naming the six halfwords at 0xA8 and keeping the counter signed and 16 bits wide restores the multiplication order. The float increment goes out of scope before the counter reload. The first callback selects the second when the counter drops below the switch limit. The second always updates its output. The dispatcher passes the previous position as an unused pointer to both.

## Verification

- `python3 -B scripts/verify-threshold-records.py` checks raw, padded and linked code against retail, including the 40-entry table and dispatcher. The first callback passed 1,534 guest cases and 480 fault checks. The second passed 80 direct cases per body. All 88 words were exercised.
- In 24 two-tick sequences through the original dispatcher, 22 reached the second callback and two expired first. These tests cover the selected routes with modeled release and exit helpers.
- The native 32-bit harness ran both functions for all 65,536 counter encodings at -O0, -O2 and -O3. Six negative controls failed as expected. [Tools 439c72e9](https://github.com/gipson-dev/64CBFD-Tools/commit/439c72e97fd3e4ff16bfe57a0b6ebcde099dcfe9) also passed all seven threshold tests against both the previous and shared record layouts.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,991 of 5,246 direct matches (76.08%). Overall, 4,593 of 5,919 match directly (77.60%). The remaining 1,326 guarded functions use 93,243 rows.
