# Vertex projection callback drops two guards - 2026-12-24

The state, matrix and vertex addresses in `func_15109120` now use the same owner byte array as the other callbacks in this file. IDO emits the owner as the first operand of all three unsigned additions. The state and vertex additions at offsets 0x6C and 0x1E4 match directly. The matrix addition at 0xD4 has the retail operands but still needs to move to 0x100.

The direct match rose from 84 to 86 of 185 body words. The 264-byte frame, 16 relocations and three alignment words are preserved. The remaining 99 guards cover scheduling, register allocation and the associated branch and relocation positions.

## Verification

Run `python3 -B scripts/verify-vertex-projection.py` with the local n256 checkpoint from [Note 2904](2904-game-per-view-vertex-texture-projection-guarded-match-20261206.md). The verifier checks all three additions against retail before replaying the original instruction mapping. It checks every guard input and output including relocations.

- The guest model passed 608 cases covering 184 reachable words. The 75-word renderer passed 128 cases, including 96 callback executions and 32 skipped or filtered cases.
- Native SDK32 checks passed 4,096 executions across four compiler profiles and two calling routes. Eight deliberately incorrect variants failed as expected. The tests use bounded providers and do not establish gameplay behavior.
- Make rebuilt generated_135D00.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,233 word guards across 1,707 functions and 4,208 guard-free functions (71.14% of 5,915).
