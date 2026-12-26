# Trail emission

The trail callback `updateEffectTrail` (`func_150DCEA0`) runs through entry 4 of the dispatch table at D_8008A23C. A local declaration of the frame delta groups its load with the point-credit reciprocal. IDO now loads the delta after the division and emits both previously missing words, removing [all four guards](3524-game-effect-trail-guarded-match-20261220.md). The function retains its 272-byte frame.

## Verification

- [Tools commit 07bec508](https://github.com/gipson-dev/64CBFD-Tools/commit/07bec508a043ac8b0953a3f5f1d50bd9f8f864c2) requires all 488 words after binding 28 relocations. The former 486-word body failed this check. The compact object grew, with unchanged bodies and relative relocations across all 11 neighbors. Padding produced the identical production object.
- Run `python3 -B tools/tests/game_effect_trail_150dcea0_native.py /tmp/trail.bin` followed by `python3 -B tools/tests/game_effect_trail_150dcea0_guest.py /tmp/trail.bin` in WSL. Native tests passed 128 cases each at -O0, -O2 and -O3. Unicorn compared 1,024 paired dispatch cases with controlled services and rejected a fade mutation.
- The shared payload constructor passed its native test and 3,072 paired dispatch cases including the allocation-size negative control.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 4,004 of 5,246 direct matches (76.32%). Overall, 4,606 of 5,919 match directly (77.82%). The remaining 1,313 guarded functions use 93,098 rows.
