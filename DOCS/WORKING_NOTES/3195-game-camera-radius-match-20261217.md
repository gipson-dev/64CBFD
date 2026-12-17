# 3195. Camera radius adjustment, 2026-12-17

`func_1512C20C` in `conker/src/game/generated_157840.c` now matches the 156-word slot starting at ROM 0x1596BC. Ten of the file's 15 functions match. All 14 neighboring slots were unchanged.

## What the code does

A nonzero request at offset 0x948 triggers a horizontal distance check against the radius at 0x938. Inside the radius, the routine projects the position onto the circle around the pivot, computes the heading to the focus and applies a five-degree turn when the absolute heading delta is below 35 degrees. It restores the original camera height. The pivot height stays zero. The global `D_800895B0` receives the distance measured before the turn.

At or beyond the radius it copies the stored heading. With no request it clears the adjusted heading. Both fallback paths zero the global distance. Every path clears the request.

## Evidence and limits

The two original calls at 0x15122FE4 and 0x15123010 pass the saved camera pointer in the delay slot. Both belong to `func_15122C5C`, which is still a placeholder. All ten outgoing calls reach matching functions. The structure names describe the observed accesses.

IDO emitted 155 words and a 112-byte stack frame. Of those words, 125 stayed in place unchanged. The 30 guarded replacements reorder independent operations and adjust one branch displacement. One NOP follows the zero transfer at word 31. The padded object matches the original instructions with all 16 relocations. Five paired links agreed across different address placements.

The simulator entered through each retail JAL and its delay slot, with modeled helpers. Across 256 cases the compiler and padded versions agreed with retail on outputs, helper arguments and preserved registers. Coverage reached 153 of 156 retail words. Indices 119, 138 and 145 were not executed. The native harness checked 256 fixtures at each of GCC -O0, -O2 and -O3. Eight guest mutations and five native mutations failed as expected. No full caller execution or visual gameplay test was performed.

The isolated and installed test suites each passed 462 tests. The dependency audit rechecked 11,476 shared helpers and fixtures. The private and production builds agreed with the independent whole-image prediction, with all 1,454 other objects unchanged. The ELF changed in 552 bytes, comprising 499 code bytes and 53 metadata bytes. The metadata changes cover 22 symbol-table and 31 string-table bytes, including a three-symbol reordering. Only the camera routine changed size.

Production ELF SHA-256 was `8cec538f7893582fb0a1b5dba36b1d2d2233cd35b14657bc273e0a0880303425`. Private evidence SHA-256 was `b1e8e7ed877af132182c07ab9c4bfef110fd6e3fb57a89def589381b44f58680`.

The sampled PC-port generated file contains empty bodies for the camera routine and its caller. Active host build provenance remains unverified. No host files, saves or Release artifacts were changed.

## Recount and next work

Total 5,159 / 5,527 (93.34%). Game 4,486 / 4,854 (92.42%). Init 492 / 492 and Debugger 181 / 181. Zero drift. Another 92 matches reach 5,251. Investigate `func_1512B1B8` next, including the two original calls to `func_1512B630`. The separate collision query `func_150AC9C0` remains open.
