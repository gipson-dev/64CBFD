# Ring trail cross product - 2026-12-31

[drawRingTrail](../../conker/src/game_1897A0.c#L176) (func_1515C6F4)
uses the X delta temporary for the scale once the loop has computed all
three cross product components. The opening segment retains its separate
scale. Combining both changed the stack frame and instruction count.

The compiler now matches 392 of 554 words directly, up from 386.
The [native test](../../tools/tests/game_ring_trail_1515c6f4_native.py)
reverses the f2 and f12 operand exchange at 18 instructions and verifies
the prior compact body. Six guards were deleted and 12 expected words
changed. All 17 relocation sites and the 320-byte frame were preserved.

## Verification

- [Ring trail verifier](../../scripts/verify-ring-trail.py) checks every
  remaining guard, the linked slot, 1,024 paired guest cases, a texture
  mutation and 256 native cases at both -O0 and -O2.
- All seven neighboring functions retained compact code and bindings.
  The fitted object was byte-identical. Production preserved all 1,475
  objects, the ELF, map, binary and progress CSV. All 5,919 converted
  functions matched without drift.
- The 67,108,864-byte US ROM reproduced SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
