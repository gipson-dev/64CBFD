# Tapered triangle renderer drops 22 guards

Starting at 48b9b6950, [drawTaperedTriangle](../../conker/src/game/generated_183640.c#L246)
(func_151564F8) keeps a local owner pointer and reuses the squared
magnitude variable for the square root after the zero check. The
0x98-byte frame, floating-point calculations and vertex writes now
match directly. All 12 relocation sites are unchanged. IDO emits
241 of 256 words directly. The 15 remaining guards at 0xC0 through
0x140 retain their original raw and replacement words for material
and render flag register assignments.

[The verifier](../../scripts/verify-tapered-triangle.py) compares raw and
retail behavior across 1,568 guest cases, 40 connected cache and copy
cases, four alias cases and 16 caller cases. Native SDK32 checks
cover 1,568 cases each at O0, O2 and O3 with ten negative controls.
The width control halves the numerator independently of the name
of the length variable. These checks do not cover hardware rendering.

The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
