# Game packed texture coordinate schedule

[updatePackedTextureCoordinates](../../conker/src/game_83300.c#L4521) (func_15062D10) modifies the two 12-bit coordinates in a command while retaining its high byte. The strict single-wrap comparisons, absolute mode and six-argument ABI from [Note 2113](2113-game-packed-command-coordinates-guarded-match-20261105.md) are unchanged.

Taking the entry argument's address keeps the incoming stack slot under IDO. The bank pointer is consumed before the union is reused for width. The command word temporary holds the extents first, then the coordinates. This restores the retail read order, including the coordinate load in the branch delay slot. All 69 words follow the original schedule with four unchanged relocations. Forty words match directly. The remaining 29 guards adjust register fields only.

## Verification

Run `python3 -B scripts/verify-game-actor-texture-rotation.py` with the repository on PYTHONPATH. The verifier now passes raw and fitted instructions directly to the symbolic comparison. It checks 265 states over 17 paths, including memory event order and branch conditions, then compares the linked bytes with the US image.

Private MIPS replay checked 466 cases per implementation, including 24 alias cases. The original 21 call windows passed 84 checks per implementation. The native 32-bit grid covered 655,372 cases per profile at -O0, -O2 and -O3. Each rejected four mutations to the strict comparisons, absolute mode and coordinate masks. The caller checks cover the call windows only. Live gameplay was not tested.

The fitted object including 88 neighbors and the independently linked ELF stayed byte-identical. Production verified 1,475 objects, 20,292 symbol entries, 132 retained assembly functions and 5,919 exact linked functions. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
