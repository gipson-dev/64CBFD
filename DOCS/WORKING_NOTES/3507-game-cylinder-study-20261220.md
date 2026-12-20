# Rotated cylinder segment test

2026-12-20 ? Production base `b4c91d73` ? Tools `822f3175`

The caller `func_150A34B0` rejects disabled records and low flag bits before invoking `func_150A3504`. The candidate transforms both endpoints to local space, intersects height and radial intervals with the segment, then rotates the earliest shared point back to world space. Retail accepts a tangent but rejects a segment parallel to the cylinder axis.

## Reproduction

1. Run `tools.tests.test_game_cylinder_150a3504_study.CylinderStudy.test_owner` under WSL. The IDO trial preserves 27 neighbors, the 176-byte frame and all four call sites. It emits 346 instructions in a 347-word slot with one trailing zero. Of the executable words, 106 match after binding.
2. Run the same class's `test_z_segments` with Unicorn. The real caller, angle setup and trigonometry code gave identical results in 1,024 paired trials with distinct stack fills. There were 151 hits and 873 misses. The checks include input preservation, output boundaries and trigonometric arguments and results.
3. Run `tools.tests.test_game_cylinder_native_150a3504_study` under WSL. The 32-bit replay uses captured trigonometric responses and checks the arguments before returning each response. All cases passed at -O0, -O2 and -O3. Six mutations failed as expected.

Production still has the stub. Review compiler differences, actual Make padding and the full linked image before adoption. The count remains 5,422 / 5,512.
