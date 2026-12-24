# Shared symbol offsets match without guards - 2026-12-24

The compiler already uses the correct field offsets. The padder used to emit relocation records in instruction order. When two loads share a base symbol, that order can pair a high half with the wrong signed low half. This can change an address if one offset crosses the 0x8000 boundary. Tools commit `c786d2a3` extends the existing relocation order option to generated slices. Make requests compiler order for nine routines across seven objects. No C changes were needed.

| Function | Operation | Guards removed |
| --- | --- | ---: |
| func_1507515C | Find the first attached actor in 26 slots | 6 |
| func_150626EC | Submit linked requests in the first 25 slots | 2 |
| func_150A019C | Update the record timer | 2 |
| func_150A29C8 | Test occupancy by mask or collision query | 2 |
| func_151EA15C | Draw the multiplayer panel | 2 |

The same ordering protects earlier guard-free functions func_15063C60, func_150727F0, func_151DCEF0 and func_151DCFD8. Their counts stay unchanged.

## Verification

Run `python3 -B scripts/verify-shared-addresses.py` with the local US image, ELF, built objects, Unicorn and SDK32 toolchain.

- Private compact and padded bodies agreed in bytes and ordered relocations. All nine matched retail after linking. The verifier checked rebased field addresses with low halves 0x1000, 0x7FFC, 0x8000 and 0xFFFC.
- Guest and native actor, timer, occupancy and panel checks passed, including 2,048 actor-pool cases and 6,148 guest timer cases. The occupancy test now isolates its declarations using the current signature of func_150A09D0. Live gameplay and hardware were untested.
- Make ran nine compiler invocations. All seven objects matched independent predictions. The other 1,468 objects, ELF, map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,126 word guards across 1,671 functions and 4,244 guard-free functions (71.75% of 5,915).
