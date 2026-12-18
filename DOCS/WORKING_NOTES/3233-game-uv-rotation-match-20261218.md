# 3233 - Texture coordinate rotation

`func_15094AB8` reads signed coordinate pairs and writes the two texture fields of each vertex. It converts the angle to radians, computes sine and cosine once and rotates around the integer half-width and half-height expressed in units of 1/32 texel.

## Compiler and layout

The default compiler profile unrolls the rotation loop four times. The two-way profile matches all 248 body words in a 64-byte frame with four relocations. Applying that profile to the whole module also changes `func_1509499C`. The Make rule selects only the rotation routine from the paired object. The other 18 functions retain their existing code and relocations.

Retail contains an additional return and delay slot at 0x15094E98 after the normal epilogue. The aligned ROM scan found no direct call, jump or pointer to that address. This does not establish the original source boundary. One expected-word guard leaves the final C delay slot unchanged and inserts the second return. Zero padding supplies its delay slot. The complete 250-word retail span matches. Only the first 248 words are direct C output.

## Verification

- Five link layouts agreed with independently assembled retail code. Private and production Make captured both compiler outputs. All 1,455 objects were checked. The other 5,947 function bodies and 189,088 protected bytes stayed unchanged. Production ELF SHA-256 is `5a4e6c83fa4f6c8df3f83b1d416f74396c90ccbdee2531a530e731089d7fafbf`.
- The installed callers `func_15062E24` and `func_1511D9E4` match. The call at 0x1511D314 was exercised from retail only because `func_1511CB44` remains unfinished.
- Across 128 cases the MIPS replay covered all 248 body instructions. It checked the three caller windows, argument order, trigonometric inputs and ordered vertex writes. The replay simulated sine and cosine and separately checked their installed slots. Native 32-bit C passed at -O0, -O2 and -O3 and detected six mutations. The sibling port already contains generated code. No port changes or gameplay tests were made.

The recount gives 5,197 / 5,527 overall (94.03%) and 4,524 / 4,854 Game (93.20%). Another 54 matches reach 5,251.
