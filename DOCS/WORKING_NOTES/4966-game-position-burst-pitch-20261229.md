# Game position burst pitch

[dispatchPositionBurst](../../conker/src/game/generated_1355D0.c#L20) now emits 72 of 105 instructions directly. Keeping the angle, angle range and pitch assignments together exchanges two private halfword stores under IDO with -O2 -g3. Word 69 stores the pitch at frame offset 0x4C directly. Word 71 still needs a guard. The 136-byte frame, 16 relocation sites and three alignment words are unchanged.

[The verifier](../../scripts/verify-position-burst.py) checks the packet block symbolically and protects the pitch instruction. It also checks that changing the pitch from -64 to -63 fails the native fixture. A separate trial using a temporary for the scale increased the stack frame to 144 bytes and was discarded.

## Checks

- Retail and compiler output passed 321 direct cases, 12 connected helper cases and 13 caller cases. The native harness passed 289 finite cases each at O0, O2 and O3 and rejected speed and pitch mutations. Lower-level providers were modeled.
- Eight raw and eight fitted GNU rebased links passed. All 1,475 production objects stayed byte-identical. The independent and production ELF files matched. All 5,919 converted functions matched without drift. The full 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
