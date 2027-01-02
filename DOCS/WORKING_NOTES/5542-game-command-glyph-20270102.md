# Command glyph lookup

[lookupCommandGlyph](../../conker/src/game/generated_6E770.c#L597)
(`func_15042C40`) now emits all 65 words directly. The unsigned byte
argument promotes to two signed 32-bit locals. One preserves the original
byte for the space check and the fallback. The other holds the ASCII
value during case folding and becomes the scan index after the first
three entries. The input range is 0 through 255. The two callers, the
byte argument and the signed return type are unchanged.

This removes nine register substitutions at word indices 35, 38, 43,
48, 53, 56, 58, 59 and 60. All eight bindings and the seven neighboring
functions stayed intact. The private fitted object, ELF and linked code
matched baseline. The map matched after normalizing private paths.
Production retained all 1,502 tracked object hashes.

[The verifier](../../scripts/verify-command-glyph.py) now rejects any
guard on this lookup. It compiles the source from the Make command,
compares the bound function to the linked slot and US image and runs
all 256 input bytes on three tables per stream. The existing native
32-bit harness also passed 2,655 cases at each of -O0, -O2 and -O3,
including first matches at every table position and memory canaries.
No live gameplay or hardware test ran.

Game reaches 4,591 direct matches. Overall 5,226 functions now match
directly, leaving 693 guarded functions and 64,824 guard rows.
