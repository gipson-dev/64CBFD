# Direct US ROM comparison - 2026-12-24

At 85d12461 the production ELF SHA-256 was `fefbbbf0a86b9019a583f02bb5a3462bff7befc9fd92c943ccba803096899471`. Run `python3 -B scripts/verify-us-rom.py` under Linux with the private US assets and a current production ELF. This check starts from the ELF. Rebuilding source objects is a separate step.

The verifier extracts the linked code and data, splits and recompresses Game, then reads all 63 streams in conker.ld order directly against baserom.us.z64. It bypasses the outer linker for this comparison. It also runs the normal outer build, project SHA-1 check and cmp. Both checks use the same extracted sections, compression tools and private assets. Neither consults progress.csv.

| Fresh stream | Start | Exclusive end |
| --- | --- | --- |
| Header | 0x00000000 | 0x00000040 |
| Boot | 0x00000040 | 0x00001000 |
| Init | 0x00001000 | 0x0002D4B0 |
| Game RZIP | 0x00042450 | 0x0019EA88 |
| Debugger | 0x0019EA88 | 0x001A37E0 |

The local cached assets/init.us.bin measured 181,376 bytes, 48 short. Both paths used the fresh 181,424-byte Init. The cache was left untouched. The other 58 inputs come from the private asset tree.

All 67,108,864 bytes matched. Direct SHA-256 `32e6a8b970ec12ac5f782344945aa0c98a193832eefb687529d03bab6948714b` also matched an independent Get-FileHash of the reference. The linked ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The extracted 2,467,288 bytes passed SHA-1 `842e3d348e3c8ae0039e2ab367ad492f9b5266d8`.

All six synthetic cases passed with `python3 -B scripts/test_us_rom.py`. They cover stale cache substitution, missing fresh Game, duplicate layout entries, shifted boundaries with unchanged bytes, a second-chunk mutation and extra reference data.

No conversion or guard credit. In a separate isolated IDO experiment, declaring the unused opcode as register or assigning it before the indirect call did not eliminate the incoming argument store in func_1507B884. Reusing the argument directly for dispatch changed register allocation. Keep the void(s32) interface and its current guard pending a natural match.
