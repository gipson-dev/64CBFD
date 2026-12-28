# Game record mode registry loop - 2026-12-27

The Game function registerAndPropagateRecordMode (func_1511F990) in conker/src/game/generated_14CE30.c reads the registry count directly for lookup and peer propagation. IDO combines both mode tests into one flag load. Removing the cached count and extracting peer mode directly restores retail's count reloads, including after a possible aliasing byte write. The signature and three callers from [Note 4612](4612-game-record-mode-branches-20261227.md) are unchanged.

## Compiler output

- 98 of 162 words match directly, up from 77. The net reduction is 21 guards. All 12 relocations match in type, target and position without intervention.
- The remaining 64 differences follow a rotation of t6 through t9 and a second rotation of t0, t3 and t4 in the peer loop at indices 126 through 144. The pointer reload at 145 ends that second lifetime. Two ANDI instructions also use 0xFC in place of 0xFFFC on zero-extended byte values.
- Run python3 -B scripts/verify-record-mode-registry.py under WSL. It compiles the owner with the current Make flags and checks the reset neighbor, both register mappings, masks, all guard rows and bindings, ELF and US body.

## Verification

The existing game_record_mode_registry_1511f990 guest and native suites used the fresh unpatched object and current ELF symbols. The 2,873 guest cases covered all 162 original instructions and 24 overlap cases. Raw access traces differed in zero cases, down from 681. This does not prove equivalence for every possible fault. All 2,849 defined native cases passed both routes at -O0, -O2, -O3 and LTO. All six negative controls produced different transcripts. No gameplay test ran.

The fitted owner matched byte for byte. Focused Make retained all 1,475 production object hashes, ELF bytes, 20,292 symbols, map, binary and progress. Existing duplicate Make recipe warnings remain. All 5,919 linked functions match with zero drift and the assembly audit retained 132 entries. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
