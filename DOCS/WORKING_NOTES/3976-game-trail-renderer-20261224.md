# Motion trail renderer - 2026-12-24

Converted `func_150D9C7C` in `conker/src/game/generated_105FC0.c`. The only aligned Game data reference at 0x8008A2E8 is draw slot 17 of D_8008A2A4. The dispatcher func_15147C4C supplies the actor, command buffer and signed view index. The creator func_150D8B88 pairs this draw slot with update slot 5 and a 50-entry ring.

The renderer walks backward from the tail, starting at the actor position when flag 2 is set. It offsets each edge by four units perpendicular to the segment and the line of sight. A zero cross product collapses the edge to its center. Each quad uses one vertex packet and two triangles. On a texture wrap, the next quad starts with a copy of the last pair. Only the preceding pair has its texture coordinates shifted by 0x8000.

IDO emits 512 words in a 288-byte frame with 13 relocations. The 23 expected-word guards cover the camera and alpha loads, command cursor scheduling, triangle packet registers, two normalization branch delay slots and affected branch displacements. The padded object matches the original 514-word slot. This conversion is guarded.

## Verification

- Run `python3 scripts/verify-150d9c7c-ribbon.py` with Unicorn and IDO available. The unpatched C passed 1,152 comparisons against the original MIPS code, including calls through the dispatcher, allocation failures, degenerate segments and ring capacities 8 and 50. Graphics setup, allocation, camera and copy helpers are modeled. The test compares helper arguments, returned cursor, vertex bytes and display lists.
- Private 32-bit native builds at -O0 and -O2 passed the 1,024 eight-entry cases. Reversing the edge direction or changing the seam adjustment failed comparison at each optimization level.
- Production Make rebuilt one owner. All 1,475 objects, ELF, map and binary stayed identical. The data layout audit covered 189,088 bytes. All 5,906 converted slots match after linking, with 95,949 guard rows and 4,111 guard-free functions.
- The full 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The inventory verified all 541 original slots. There are 145 assembly slots totaling 98,032 bytes, including nine frames for further review.

The same dispatcher reaches func_1514803C at slot 1. Inspect its actor format before reusing any trail assumptions. No host-port source change or runtime visual claim.
