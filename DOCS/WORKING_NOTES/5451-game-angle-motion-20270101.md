# Commanded angle motion matches directly

Starting at e35f99311, [updateCommandedAngleMotion](../../conker/src/game/angle_motion.c#L30)
(func_1511E780) selects both switches from the signed upper half of
actor->control. Only local speed and extent values change between
the two switches. IDO shares the control load and uses the retail
register throughout. All six word substitutions were removed.

[The verifier](../../scripts/verify-angle-motion.py) requires all 308
words to match directly, checks all 29 bindings including the existing
jump-table translation and verifies the 14 switch targets. The guest
harness passed 1,536 cases on each of the raw and fitted images. Native
O0 and O2 each passed 1,536 cases. No hardware testing was performed.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
