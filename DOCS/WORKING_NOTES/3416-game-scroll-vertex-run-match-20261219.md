# Note 3416 - Texture vertex run

## Behavior and reachability

Two retail calls at ROM offsets 0x139A0C and 0x139BB0 correspond to the paired lookups in func_1510C4AC. Both request occurrence zero and use the count and first vertex to save texture coordinates.

The scanner resolves the resource before reading the texture table. It recognizes signed texture and end commands, follows vertex loads, and decodes single, double and packed four-triangle commands. When triangles reuse an earlier load, the scanner counts intervening texture changes on the backward pass. Only the first selected triangle group trims the lower bound. The last load and its maximum index determine the exclusive upper bound.

## Byte comparison

IDO produces 342 words with a 168-byte frame. The 25 expected-word entries keep the end opcode live across branches, reschedule the stage test, move two exit computations into delay slots and return the pointer difference directly in v0. One insertion and four omissions yield the retail 339 words. All three relocations and surrounding function text remain intact. The raw compiler output alone is not byte-exact.

Tools commit `e6a44958` checks 6,048 valid lists spanning missing and skipped matches, multiple loads, backward searches, mixed triangle formats and both exit commands. Retail, unpatched and guarded MIPS code passed with a mocked resource lookup. Freestanding 32-bit GCC passed at -O0 and -O2 with big-endian display-list storage. The linked production regression suite passed all 30 tests. Malformed lists, live gameplay and hardware remain untested.

The predicted, isolated Make and production ELF SHA-256 is `c0f70480af2c3cbf52be639ba6bc28342536d48d1bdf9345504600d371447db3`. No symbols moved. Checks preserved 5,925 other named functions and 189,088 protected bytes.

Total 5,368 / 5,513 (97.37%). Game 4,695 / 4,840 (97.00%). All 145 remaining differences are in Game with zero address drift.
