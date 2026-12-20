# Rotated cylinder segment test in production

The former zero-return stub in generated_CDE80.c now clips the segment against the record's height and radial bounds. The caller retains the disabled and flag checks. [Note 3507](3507-game-cylinder-study-20261220.md) describes the algorithm and test sequence.

## What matches

IDO emits 346 instructions with a 176-byte frame. After binding, 106 words match directly. The 240 expected-word guards cover address generation, register choices, spills, floating-point expression scheduling and branch delays. All eight relocations stay at their original offsets, including the four calls at words 278, 281, 301 and 304. The final zero fills word 347 of the slot. This is a guarded match.

The two compilations use the normal profile for the clipper and the existing -Wo,-rege,7 override for func_150A11C4. The 27 neighboring functions retain their code and relative relocations. The ELF symbol size changes from 28 to 1,384 bytes.

## Verification

The unguarded candidate and retail agreed across 1,024 paired MIPS cases with 151 hits. The native 32-bit replay passed at -O0, -O2 and -O3 with recorded trig responses. Six mutations failed. These are bounded tests. In particular, IDO can compare the discriminant terms before subtraction. The guards restore the retail subtraction before the sign test. Exceptional floating-point inputs and host gameplay have not been qualified.

The predicted, isolated Make and production ELFs agree at SHA-256 `e824806f21e62ee45c94581cc32fcda16f68aa32318952cba079aeee18918265`. The comparison preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. The production recount reached 5,423 / 5,512 overall and 4,750 / 4,839 in Game. The host port was unchanged.
