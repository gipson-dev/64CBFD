# Radial spray and effect payload match without guards - 2026-12-24

The [radial spray](3274-game-radial-spray-match-20261218.md) and [effect payload](3243-game-effect-payload-match-20261218.md) now compile separately into the same 176A00 text slice. Their C bodies are unchanged. IDO starts each read-only section at offset zero. This lets the linker resolve all 19 floats through two section bases, removing 38 instruction guards.

| Source under conker/src/game | Function | Pool | Floats | Words | Guards removed |
| --- | --- | --- | ---: | ---: | ---: |
| generated_176A00.c | func_1514AB5C | D_800A57B0 | 7 | 144 | 0 |
| radial_spray.c | func_1514B034 | D_800A5810 | 9 | 204 | 18 |
| effect_payload.c | func_1514B8E4 | D_800A5860 | 10 | 201 | 20 |

Tools commit `a6eefa8d` adds `--literal-object` to the generated slice builder. Each extra object must define a single unpatched function with literal references. Make excludes these two sources from standalone link slots. The shared parameter type lives in `include/game/radial_spray.h`. The split describes the verified build layout. The original source file boundaries are unknown.

## Verification

Run `python3 -B scripts/verify-effect-pools.py` with the local US image, ELF, built object, Unicorn and SDK32 toolchain.

- The compact and padded bytes agreed with compiler relocation order preserved. The verifier checked all 405 words, 19 floats and signed low-half carries. The other 34 compact bodies and bindings stayed identical. The pool checker also rejected missing and swapped objects, a changed literal and a changed instruction.
- The spray replay covered 32 inputs. The payload checks covered 256 guest cases and 256 native cases at each of O0, O2 and O3, including allocation failure and the optional offset. Each native build rejected a changed scale. Helpers were mocked. Live gameplay and hardware were untested.
- All 29 regression tests passed, including the ground flash caller, spray, payload, billboard submission and padding tests.
- Make ran three IDO compilations for one object. The production object and ELF matched the private predictions. Only symbol and string tables differed from the prior ELF, with all symbol identities intact. The other 1,474 objects, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,078 word guards across 1,668 functions and 4,247 guard-free functions (71.80% of 5,915).
