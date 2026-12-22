# Point and surface emitter bases - 2026-12-22

## Recovered paths

- func_1514FB98 builds tangent and bitangent vectors from the point emitter direction. It submits the body at offset 0x10 only when the basis helper succeeds. Three calls come from func_150D728C, func_151BFDA0 and func_151BFE84.
- func_1514FBFC derives a basis from three signed triangle vertices. It normalizes each vector and reverses the face normal only when its dot product with the requested direction is negative. The emitter body starts at 0x24. Five calls come from func_150D728C, func_151BB61C, func_151BFE84 and two sites in func_151C899C.

## Verification against c5a48868

The 25 and 59 IDO words match directly after binding two and six calls respectively. No new guards or compiler flags were needed. The padded generated_17CAF0 object matches the baseline. MIPS emulation exercised both functions with the linked geometry routines, intercepting func_1514F8F8 to inspect submission arguments. All 1,536 cases passed across 256 slots, both directions and degenerate inputs. The 32-bit native harness also checked perpendicular normals, forwarding and failure paths using controlled helpers. It passed 262,144 calls and rejected ten mutations.

Actual Make left all 1,475 object hashes, map, guard CSV and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only these two language classifications changed in the aggregate and Game CSVs. The linked recount gives 5,575/5,575 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
