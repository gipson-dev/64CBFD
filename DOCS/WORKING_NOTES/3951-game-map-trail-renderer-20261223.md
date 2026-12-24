# Map trail renderer - 2026-12-23

The last assembly provider in generated_133190.c, func_151067B8, is now C. The US image contains a callback pointer at ROM 0x230C70 (0x8008C1B0) and no direct Game JAL. The renderer takes the display list, record and signed halfword view. A failed vertex allocation returns the incoming list. Each successful sample writes three vertices. The first tangent looks forward, then the edge order reverses for backward tangents to preserve triangle winding. The threshold compares the squared length before normalization.

## Matching

The 256-byte IDO frame and 18 relocations are preserved. The compact routine has 429 words, 90 at identical offsets after binding. The 29 checked rows omit one word and insert four to recover 432 retail words. Four rows bind the threshold loads to D_800A2418 and D_800A241C. Placing this definition last preserves the two older fractional literals at compact offsets 0 and 4. The verifier compares all 16 pool bytes to retail before binding offsets 8 and 12. The remaining rows schedule the blend constant, independent loads and point copy, restore both squared length spills at SP+0xCC, and adjust branches and delay slots. This is a guarded match. There are 95,638 guard rows and 4,103 C functions without rows.

## Verification

Run python3 -B scripts/verify-151067b8-trail.py --controls with the US inputs and IDO available. Retail and unpatched production C each passed 2,016 cases. Six mutations failed as expected. The harness uses the real point lookup and models external services. A private 32-bit native harness matched 135,040 bytes across 320 cases at each of -O0, -O2 and -O3. The two earlier pointer/integer diagnostics at calls to func_1510761C remain. No visual or gameplay test was run.

Targeted Make rebuilt one owner. All 1,475 objects, map, linked image, reference binary and 189,088 protected data bytes stayed identical. ELF SHA-256 is 5b28109dc0463299cdc51cac9d32aee4c9ffc670411ee363eaeaab847973bf48. Only the renderer language changed in progress. All 5,889 converted functions match. scripts/verify-us-rom.py reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The follow-up Make dry run was current.

The inventory covers 541 original assembly slots. 162 remain (121,524 bytes), including 27 frames needing caller and ABI review. The sibling port was left unchanged.
