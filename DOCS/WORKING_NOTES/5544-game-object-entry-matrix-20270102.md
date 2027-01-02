# Object entry matrix

[buildObjectEntryMatrix](../../conker/src/game/generated_11F780.c#L82)
(`func_150F2518`) now emits all 34 words directly. Advancing the entry
pointer by the signed offset and then by 0xF8 recovers the original load
register. Forming the destination from the array base at record + 0x78
before adding the 64-byte page offset recovers the remaining registers.
The page byte is read after the rotation call.

The seven guards from [Note 577](577-game-object-entry-matrix-builder-match-20260930.md)
are gone. Raw word indices 7, 8, 15, 16, 18, 19 and 22 changed. The
96-byte frame, four relocations and eight neighboring functions stayed
intact. The private fitted object, ELF and linked code matched baseline.
The map matched after normalizing private input and output paths.
Production retained all 1,502 tracked object hashes.

[The verifier](../../scripts/verify-object-entry-matrix.py) checks the
compiler output, linked slot, callback slot 6 and dispatch window at
0x1513B890 against the US image. It runs all 256 page values through
the caller and callback, plus 256 native cases at each of -O0, -O2 and
-O3. The rotation model changes the page and seeds all matrix elements.
The conversion model checks the destination, translation row and the
remaining elements. These checks cover the callback contract. They do
not exercise the actual graphics helpers or live rendering.

Game reaches 4,592 direct matches. Overall 5,227 functions now match
directly, leaving 692 guarded functions and 64,817 guard rows.
