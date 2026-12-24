# Radial effect and translation matrix - 2026-12-23

Declaring speed before the packet in `func_150B2570` restores all 32 stack offsets in the 120-byte frame. The compiler emits 115 instructions with 24 relocation bindings. The 116th slot word is zero padding.

In `func_15158920`, declaring scale and a four-byte pad before the matrix places the workspace at SP+0x18 in the 96-byte frame. All 64 words and five bindings match without the 22 offset corrections. Tools commit `42e05e00` recognizes the exact alternate owner and matrix hashes. Both owner builds passed the renderer pool check. Mutating another function, the matrix or a literal failed in each build. The 48 pool bytes and 22 literal reference sites remain checked.

The bound code matches US offsets 0xDFA20 and 0x185DD0. The guest tests passed 445 radial and 256 matrix cases. Native radial tests passed 437 cases each at -O0 and -O2 and rejected a changed return value. Native matrix tests passed 12,288 cases across -O0, -O2 and -O3 and rejected nine mutations.

Production rebuilt both objects against the reduced patch table. All 1,475 object hashes, ELF, map, binary and progress files stayed identical to the 0c2be263 baseline. All 189,088 Game data bytes passed. The linked recount remains 5,887/5,887 with 4,100 functions free of word patches and 95,637 patch rows remaining. The original 541-slot audit still finds 164 assembly functions. Independent US ROM verification passed at 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. No conversion credit or gameplay claim.
