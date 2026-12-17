# 3166. Quarter-scale tilted quad in `func_151B14AC`

December 16, 2026

`func_151B14AC` replaces a zero-return placeholder in `conker/src/game/generated_1DD500.c`. All 223 instructions match the US ROM directly from C. The production recount is **5,130 / 5,527 (92.82%)** overall and **4,457 / 4,854 (91.82%)** in Game. Init is 492/492 and Debugger is 181/181. Address drift is zero. Another 121 of the 397 differing functions would reach 5,251.

## Callback behavior

`func_1513DB00` selects a vertex callback with the byte at actor offset `0x73`. Slot 16 of `D_80089E1C` at `0x80089E5C` (US ROM `0x22E91C`) points to this function. The dispatcher passes the actor and a sign-extended view number through the indirect call at `0x1513DC24`.

The callback asks `func_151D5D60` for a 64-byte vertex buffer. It returns null on failure. A fresh allocation requires two copies of the actor's vertex template. The second copy reloads the destination pointer. Existing buffers retain their texture and color data.

The view basis projects the horizontal displacement between two points. Slot 13 uses the actor's tilt factor at `0x12C`. Slot 16 multiplies the square root of the absolute projection by **0.25**, caps it at `D_800AA2FC` (π/2), then applies the sign. Sine and cosine rotate the width and height offsets. The four vertices receive truncated coordinates and zero flags. Both paths that produce vertices return the original cursor.

## Verification

- The 892-byte slot spans `0x151B14AC..0x151B1828` (US ROM `0x1DE95C..0x1DECD8`, exclusive end). The 104-byte frame, 13 relocations and five direct call sites match. The Makefile and guard ledger are unchanged.
- The complete five-stage build includes assembly processing for `func_151B03B8`. Independent comparisons covered IDO output before assembly processing, the processed object and the padded object. All 15 neighbors stayed fixed. Thirteen of the 16 functions in this file now match. The remaining three are `func_151B0B88`, `func_151B118C` and `func_151B1B34`.
- Fifteen GNU links checked five address placements. The shared tilt tests covered all 223 instructions in 576 direct and dispatcher runs for slot 16. Five instruction mutations were detected. The native harness passed 36 cases at each of `-O0` and `-O2`, including both clamp directions with different actor factors. The isolated and installed suites each passed 388 tests. Shared checks passed in both tool environments with 11,429 unchanged dependencies fingerprinted.
- The independent assembly substitution, full-image prediction, isolated Make and production Make agree with zero exclusions. The 694 changed bytes comprise 646 code bytes, 23 symbol table bytes and 25 string table bytes. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes are unchanged. The next ordinary Make plan requires zero compiler invocations.

Production ELF SHA-256 is `66a6b89178fe7f44bca8aa97664efe1164580d16e87379acf29ad3cdc8b85077`. The private evidence archive SHA-256 is `cda1f2725bcbc2aae35a8d93c168578f3abcf75667dbf1ab1e63e7f6c6b58439`.

## PC port and next step

The sampled `64CBFDOGL` generated source contains an empty callback. Its use by the active host build is unconfirmed. No host files, Release artifacts or saves changed. Gameplay remains unverified.

Compare `func_150AF328` with the related particle emitter `func_150EC6B0`. Check the color constants, randomized extents, literal addresses and callback registration before adoption.
