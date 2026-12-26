# Game effect scheduling

Five Game routines now compile directly to retail instructions. Local scopes keep the constants and declarations with their uses. The new names are available in `cbfd_function_names.h`.

| Function | Name | Scheduling change | Words | Relocations | Guards removed |
| --- | --- | --- | ---: | ---: | ---: |
| func_150C9DC4 | emitRingSprite | Scope the minimum lifetime and count | 174 | 30 | 7 |
| func_150E76D0 | emitRandomEdgeEffect | Scope the side tag count to the side variant, restoring the exit delay load | 177 | 10 | 7 |
| func_15108850 | createPhaseEffectPair | Limit lifetime and kind constants to child creation | 153 | 6 | 10 |
| func_151A9BA0 | probeActorHeightAndPlaySound | Scope the depth to the probe | 64 | 5 | 7 |
| func_151D57F8 | traceActorAttachment | Declare the scale where the conditional trace uses it | 136 | 13 | 9 |

## Verification

The five raw functions match at all 704 words and 64 relocation sites. The edge emitter grew from 176 to 177 words. All 122 neighboring functions retained their instructions and function-relative relocation bindings.

- `scripts/verify-ring-sprite.py` passed 780 direct and 48 caller cases, 512 native cases per profile and three mutation checks.
- [Random edge emitter tests](https://github.com/gipson-dev/64CBFD-Tools/blob/45bf28161266368e8495cf5d12d61da577e8e5cc/tests/test_game_random_edge_emitter.py) passed all seven tests including 144 guest combinations. The test requires the full exit sequence from IDO.
- `scripts/verify-phase-constructor.py` passed 528 guest cases and 512 native cases per profile.
- `scripts/verify-height-probe-spills.py` now checks all four probes directly. Each passed 648 cases per guest image and the native checks.
- `scripts/verify-attachment-trace.py` passed 400 dispatched traces with linked normalization, 16 native cases per profile and three mutation checks. External services use controlled fixtures.

Native profiles for the four scripts were -O0, -O2 and -O3. The production rebuild preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and all 132 assembly slots remain unchanged. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game now has 4,010 direct matches of 5,246 (76.44%). Init remains at 429 of 492 and Debugger at 174 of 181. The remaining 1,306 guarded functions use 93,045 rows.
