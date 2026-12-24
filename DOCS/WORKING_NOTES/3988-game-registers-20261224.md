# Game register review and triangle clipping - 2026-12-24

The [register review table](3988-game-registers.tsv) covers all 22 entries marked review-registers in the frozen Note 3626 inventory. They occupy 9,696 bytes. Retain their assembly owners. The reasons include live registers across helpers, shared exits, FCSR rounding and unusual frame saves. These are decisions about current conversion safety. Original authorship is not established for every entry.

Run `python -B scripts/verify-assembly-inventory.py --registers` to check the table against the linked Game section. At c20ef664 there are 307 aligned JAL encodings in 134 distinct progress slots. Two entries have no direct JAL. The branch at 150A81FC targets 150A81A0, and the jump at 150A94D4 enters 150A94DC at 150A956C. Use `--boundaries` to inspect these transfers. A progress boundary can contain more than one callable label. Aligned words alone cannot prove execution.

## Collision interface

Run `python3 -B scripts/verify-game-clip-registers.py` with Unicorn. The script compares linked Game text and data to the extracted US image before running the code. It uses an origin-centered box with half-extents (2, 3, 4), synthetic coordinates and independent single-precision registers.

- 343 points exercise the six face, twelve pair and eight corner tests.
- 222 edge cases start in the six actual caller windows. The parents combine two vertex masks in v1. The edge test saves ra in t8 and interpolation saves its own return address in t9 before calling the face test at 150AA470. This label lies inside a mixed data and code slot.
- At the positive Y face, interpolating from -3 toward 4 gives single-precision 0x40400002. The AND at 150AA674 removes that face bit in the return delay slot. Omitting the AND failed at the first caller. Separate in-memory mutations to a pair mask and the orientation threshold also failed.
- 1,361 triangles ran through each parent. The first consumes preloaded f23 through f31. The second receives coordinates in four registers and five stack words. Both produced 772 acceptances and 589 rejections. The verifier checks the stack, the second parent's saved floating registers, all ten helper and parent entry addresses, and the four plane coefficients on acceptance.

## Two differences from exact geometry

An independent integer separating axis test rejected two triangles that both retail paths accepted. Their vertices are (1, 4, z), (4, 2, z+1), (0, 8, z-2) for z = -4 and z = 2. The orientation helper clears sign bits when absolute cross-product components fall below 1. The final three masks in t8 are 3, 3, 0. With no surviving sign bits, the projected point passes. Preserve this behavior in any later translation. The verifier compares the complete observed difference set and mask sequence.

These tests cover synthetic register and memory behavior. They do not establish runtime frequency, gameplay effects or hardware behavior. No production changes or new conversion credit.
