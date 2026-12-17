# 3194. Camera-facing trail renderer, 2026-12-17

`func_151BCA90` completes the 57 retail slots in `conker/src/game/generated_1E73B0.c`. The other 56 slots stayed byte-identical.

## Interface and geometry

Selector 10 of `D_8008A2A4` at 0x8008A2CC routes the indirect call at 0x15147CF8 in `func_15147C4C` to this renderer. Its signature is `u8 *func_151BCA90(u8 *actor, u8 *commands, s16 index)`. Each SDK packet advances the byte cursor by one Gfx. The dispatcher and all seven called functions match retail.

The renderer checks the signed sample count and requests vertex storage. It starts at the live actor or the newest saved sample and walks the ring backwards. Each pair of vertices spans the trail perpendicular to its tangent and the camera direction. The code preserves the zero-length check, texture coordinates, alpha and triangle winding. Short trails and failed allocations leave the command cursor unchanged.

## Verification

- The 1,932-byte slot starts at ROM 0x1E9F40. IDO produced the full 483 words and a 256-byte frame. Of those words, 467 matched directly. Sixteen expected-word guards adjust register fields in the allocation size, setup and second triangle packet. All 13 relocation sites remain unchanged. The padded payload and reference agreed in five paired link configurations.
- The guest simulator compared retail, compiler and padded paths in 256 cases with modeled helpers. It exercised 482 words. The skipped load at word index 111 also appears in the delay slot of the branch at index 91. The other path branches past it at 109. Eight guest mutations were detected.
- The 32-bit native harness compared 256 fixtures at each of three GCC optimization levels, including vertex fields, commands and helper arguments. Five native mutations failed as expected. Both the isolated and installed regression runs passed 459 tests each. The shared dependency check covered 11,475 unchanged helpers and fixtures.
- Ordinary Make and the independent prediction agreed across the entire image. All 1,454 other objects stayed identical. The ELF changed in 1410 bytes, with 1408 in code and 2 in metadata. No bytes were excluded.
- Production ELF SHA-256 was `03341d20a1cfae4786a80f101d3242222537ca2d39201228c4c4c5b7b5960fc1`. Private evidence archive SHA-256 was `b7c96d07cea67bae103fd9cf9736f3bacc53d599c905c3e4d77fbba4b3d1b92c`.

The sampled PC-port generated source still has an empty renderer. Its relationship to the active host build remains unverified. No host build, Release change, save edit or visual gameplay test was performed.

## Recount

Total 5,158 / 5,527 (93.32%). Game 4,485 / 4,854 (92.40%). Init 492 / 492 and Debugger 181 / 181. Zero address drift. Another 93 matches reach 5,251. The collision query `func_150AC9C0` remains open.
