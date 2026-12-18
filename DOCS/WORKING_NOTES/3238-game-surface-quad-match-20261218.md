# 3238 - Surface quad

Recovered `func_15101F50` in `generated_12DAB0.c`. The callback table entry at 0x80089E68 points to the routine. It takes an owner and a signed 16-bit view index and returns a vertex pointer or NULL.

A newly allocated pair of 64-byte buffers gets two copies of the vertex template before the routine checks bit 0 at offset 0x110. When enabled, it requests two vectors from the triangle at 0x112. A failed request returns NULL. The routine normalizes each direction in place, scales by half width and half height, and fills the selected buffer's four positions and flags. The template UV and color bytes survive.

## Match evidence

- IDO emits all 215 words with an 88-byte frame. Four bytes of stack padding position the cursor at 0x50 and the saved return pointer at 0x4C. This corrected all 64 initial differences. No guards or compiler profile changes were needed.
- Both compiler profiles and the padded object retained all 22 other functions and their constant pools. All six relocation sites and five pairs of link checks passed.
- The modeled MIPS tests covered all 215 instructions across 128 cases, including both buffers, missing allocation, disabled flags and triangle failure. Retail, raw, compact, padded and linked versions agreed. The 32-bit native harness checked the return pointer, helper order, transformed coordinates, zero flags and every retained buffer byte at -O0, -O2 and -O3. It detected six mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `3a1afda26790015f7c481f1a63b6ebfb94afb3485145adcfe6f9dbe87c643e49`.
- The sibling port already registers the 0x35C-byte overlay slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,202 / 5,527 overall (94.12%) and 4,529 / 4,854 Game (93.30%). Another 49 matches reach 5,251.
