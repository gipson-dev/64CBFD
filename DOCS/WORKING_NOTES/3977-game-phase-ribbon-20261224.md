# Phase ribbon renderer - 2026-12-24

Converted `func_1514803C` in `conker/src/game/generated_175250.c`. Its only aligned Game data reference is D_8008A2A4[1] at 0x8008A2A8. The dispatcher func_15147C4C passes the actor, command buffer and signed view index. The creator func_15147DA0 installs draw slot 1 with 20-byte samples, a 32-byte descriptor and render settings at payload offset 0x28.

The renderer walks from tail toward head. It offsets each vertex pair by the configured width along the normalized cross product of the segment and sight vectors. A zero length collapses the pair. The sample phase supplies the vertical texture coordinate. Each additional sample emits a vertex packet and two triangles.

The allocator func_151D5D60 returns the first buffer half when D_800BE9C0 is set and the second when clear. The renderer advances by one half when the flag is set. Both paths therefore populate the second half. The texture descriptor is refreshed only on a cache miss.

## Verification

- `python3 scripts/verify-1514803c-ribbon.py` compared 2,304 unpatched IDO executions with retail, directly and through draw slot 1. The harness runs the original buffer helper, texture lookup and color routines. It models heap allocation, transform, camera and graphics state helpers. It checks calls, texture cache, descriptor, actor buffer slots, returned cursor, vertex bytes and display lists.
- The private 32-bit native harness checked 2,048 cases at -O0 and -O2 against the original vertex and packet bytes and cache values. Both builds rejected deliberate edge direction and texture coordinate changes.
- IDO emits 547 words, 25 relocations and the original 288-byte frame. The 27 expected-word guards cover the command pointer spill, save and argument schedule, branch displacement and camera loads. The padded 546-word slot and entire object match. This conversion is guarded.
- Production Make rebuilt one owner. All 1,475 objects, ELF, map, binary and 189,088 protected bytes stayed identical. All 5,907 converted functions match after linking. The guard table has 95,976 rows and 4,111 functions remain guard-free.
- The full 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. All 541 original slots were verified, leaving 144 assembly routines totaling 95,848 bytes and eight frames for further review.

The next frame by size is func_1511DF6C, with an aligned data reference at 0x80088E70. No host-port files changed. These checks do not establish visual gameplay behavior.
