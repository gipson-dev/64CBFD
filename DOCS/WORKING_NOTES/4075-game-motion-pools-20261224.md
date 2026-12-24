# Motion sampler and ground emitter match without guards - 2026-12-24

The [motion sampler](3051-game-motion-sampler-match-20261214.md) and [ground emitter](3057-game-ground-emitter-match-20261215.md) now compile into separate objects before joining the original 1FA770 slice. Their C bodies remain unchanged. This preserves IDO's constant offsets within each function. The original source file boundaries are unknown.

| Source under conker/src/game | Callback | Selector | Float pool | Words | Guards removed |
| --- | --- | ---: | --- | ---: | ---: |
| motion_sampler.c | func_151CD7BC | 9 | D_800AAFC8 | 246 | 14 |
| ground_emitter.c | func_151CE6D0 | 33 | D_800AAFFC | 212 | 6 |

Shared types now live in `include/game/motion_sampler.h` and `include/game/height_result_71820.h`. Removing the sampler's seven floats shifted the following [ribbon renderer](3055-game-actor-ribbon-match-20261214.md) pool back 28 bytes. Seven existing guards on func_151D014C now expect the new compiler offsets. Their replacement values stayed fixed. All 489 linked renderer words still match. The renderer retains all 361 guards.

## Verification

Run `python3 -B scripts/verify-motion-pools.py` with the local US image, ELF, built object, Unicorn and SDK32 toolchain.

- The two compact bodies and relocation order survived padding. All 458 linked words, ten literals and rebased signed low-half carries passed. Both callback table entries and the linked dispatcher bytes were checked. The other 50 compact functions retained their bindings. Only the seven expected renderer offsets changed.
- The verifier ran 256 paired inputs on MIPS and compared SDK32 output at O0, O2 and O3. It checked ring wrap, interpolation, the strict update threshold, hidden emitters and alternating height-query success. Each native build rejected mutations to the pending interval and the effect coefficient. Helpers were mocked. Live gameplay and hardware were untested.
- The 36 regression tests for the padder and previously separated effect units passed. The production object and ELF matched independent predictions. Relative to the prior ELF only symbol and string tables changed, with all symbol identities intact. The other 1,474 objects, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,040 word guards across 1,664 functions and 4,251 guard-free functions (71.87% of 5,915).
