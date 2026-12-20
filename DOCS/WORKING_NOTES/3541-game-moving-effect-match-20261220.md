# Moving effect update

`func_15169988` dispatches through `D_8008CA20` using the signed selector at record offset 0x40. Entry 2 at ROM 0x2314E8 points to `func_15169C70`. The callback accepts a single record pointer. The floor query declaration now agrees with the recovered 32-bit coordinate and surface pointer signature in generated_13BB20.c. Three neighboring functions retained their bytes and relocations.

## Motion and contact

The callback applies gravity before updating Y. Motion bits control pulse scale and velocity-based angles. A contact requires both a downward velocity and a position below the floor plus clearance. Modes 1, 3, 4 and 8 release the record immediately after their respective effects. Mode 6 stops movement, clears the impact mode and sets a 60-tick life. Other impacts damp velocity and rotation. A rebound below 2 stops the record. A nonzero lifetime counts down into an alpha fade.

## Match evidence

Unpadded IDO emits 479 words. It keeps zero in f0 and puts friction in f2. Retail reuses f0 for friction and reloads zero with a COP1 interlock on the slow path. The 19 guards restore those registers and two words, adjust eight crossing branches and normalize five fade instructions. The native audit independently reconstructs the 481 retail words at ROM 0x197120 through 0x1978A3.

Tools commit `f14f1b70` checks native behavior at -O0 and -O2. The 960 MIPS comparisons cover ten impact values, four motion settings, six trajectories and four lifetime/alpha combinations. They compare all 256 record bytes and arguments to ten controlled helpers. A gravity mutation failed as expected. No in-game behavior was tested.

Isolated Make, independent image prediction and production agree at ELF SHA-256 `af58122be78c080d3ad3a574a1287108d181dcf611a2a5c3571334f1558130de`. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. Host recompilation output already references the routine. No host files changed.
