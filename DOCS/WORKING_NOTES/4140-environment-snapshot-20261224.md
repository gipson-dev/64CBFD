# Environment snapshot initialization

The unguarded count advanced to 4,408 of 5,919 (74.47%). The remaining 95,854 guard rows cover 1,511 C functions. At this denominator 32 more functions reach the 75% threshold.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151732E0 | 62 | 12 | 1 | initializeEnvironmentSnapshot |

The callers in game_34F20.c and game_3B920.c pass the environment context through to the initial selection helper. The original signature stays intact. Comparing the second range first and converting both signed halfwords to unsigned words restores the branch operands at offset 0x28. The conversion preserves equality even for negative inputs. This removes the last guard described in Note 2050.

When both ranges are zero the routine sets the fourth range to 100 before copying colors, ranges and values to row zero. A selection of -1 disables the provider and selects row zero. An explicit zero selects the same row with the provider enabled.

Run python3 -B scripts/verify-environment-snapshot.py for 62 raw words, 12 relocations and 40 cases per image. Run python3 -B scripts/verify-native-environment-snapshot.py for all 256 signed byte values across eight range pairs at O0, O2 and O3 with trapping undefined behavior checks. Both harnesses model the selection helper and check the other eight rows remain untouched. Live gameplay was not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
