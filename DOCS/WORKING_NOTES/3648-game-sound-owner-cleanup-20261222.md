# Sound owner cleanup - 2026-12-22

Recovered func_151AB788 and func_151AB7D8 in generated_1D6E80.c. The linked dispatchers func_1513472C and func_1513477C retain the actor in a0 while indexing D_80089AAC and D_80089AD4 with its byte at +0x3D. Entry 1 selects the recovered callbacks at table addresses 0x80089AB0 and 0x80089AD8.

Both save the owner payload at owner +0x58 before stopping a nonzero sound handle. They clear its link at payload +0x1C, then call func_151346EC or func_1513470C respectively. Using typed payload views for both accesses recovered the second unsigned handle load and stack offsets.

## Checks

- Each function emits 20 words directly with a 32-byte frame and two call relocations. Both raw bodies matched retail after relocation. No new guards.
- Fourteen MIPS cases entered through the linked dispatchers. The sound-stop test double changed the owner and clobbered volatile registers. The original link alone cleared before the correct final call.
- The native 32-bit harness swept every unsigned 16-bit handle for both functions at -O0 and -O2, totaling 262,144 calls. Eight mutation controls failed as expected. Sound position and scene sound selection regressions passed.
- Actual Make preserved all 1,475 object hashes, the map, guard CSV, all 189,088 protected data bytes and ELF SHA-256 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. Only these two rows changed language in the overall and Game CSVs.
- All 5,553 converted functions match the linked image. Independent US ROM reconstruction yielded 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
