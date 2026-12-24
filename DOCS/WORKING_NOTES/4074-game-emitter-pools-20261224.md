# Actor and surface emitters match without guards - 2026-12-24

The [actor side particle](3248-game-actor-side-particle-match-20261218.md) and [surface emitter](3179-game-surface-emitter-match-20261217.md) now compile separately into their existing slices. Both retain their C bodies. The new source boundaries let IDO start each literal pool at offset zero. The original file boundaries are unknown.

| Source under conker/src/game | Function | Base address | Floats | Words | Guards removed |
| --- | --- | --- | ---: | ---: | ---: |
| actor_side_particle.c | func_150BCBBC | D_8009FEE4 | 5 | 255 | 10 |
| surface_emitter.c | func_150CF140 | D_800A0848 | 4 | 209 | 8 |

The shared actor descriptor now lives in `include/game/actor_emitter.h`. The neighboring paired burst previously read its first constant at D_8009FEE8 + 0x14. Its 16 floats now start at D_8009FEFC + 0. The six neighboring FC5F0 floats retain D_800A0860. Neither neighbor receives matching credit. Tools commit `abd9a60a` checks the base symbols and load offsets.

## Verification

Run `python3 -B scripts/verify-emitter-pools.py` with the local US image, ELF, built objects, Unicorn and SDK32 toolchain.

- Both private compact bodies retained their bytes and relocation order after binding the section bases. All 464 words and nine constants matched the US image. Rebasing across the signed low-half boundary preserved the load addresses. The two neighboring routines and all 22 of their constants also matched.
- The actor test ran 256 guest inputs and compared initialized descriptor fields on 32 submissions against SDK32 at O0, O2 and O3. All three native builds rejected an altered size multiplier. As in the original wrapper, the test discards the result on type-32 paths where the C function has no defined return value. A valid actor is required.
- The surface emitter passed its guest replay and 146 native cases per optimization. All 36 regression tests passed. Helpers were mocked. Live gameplay and hardware were untested.
- Four IDO invocations rebuilt two objects. The production objects and ELF matched the private predictions. Only symbol and string tables differed from the prior ELF, with all symbol identities intact. The other 1,473 objects, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,060 word guards across 1,666 functions and 4,249 guard-free functions (71.83% of 5,915).
