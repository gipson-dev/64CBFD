# Actor endpoint swap - 2026-12-22

## Game slice 1EF500

func_1513DF9C routes category 4 to D_80089F64[8] when bit 22 of the word at actor offset 0x58 is set. The callback address is at VA 0x80089F84 (ROM 0x22EA44). The new definition uses the dispatcher signature, including the signed 32-bit guest event address.

Command 0x2D swaps the target at offset 0x1A0 and its index at 0x1A4. If the target matches the first endpoint the callback takes the second endpoint and its index. Otherwise it checks the second endpoint and copies the first pair on a match. If both endpoints are equal, the first comparison wins. Other commands and unrecognized targets leave the actor unchanged.

## Verification

IDO matched all 23 words without guards or relocations. The padded object preserved the D_800AAA7C read-only data binding. The 9,216 guest cases entered through the real dispatcher across all command bytes with distinct, null and equal pointers. Tests compared 512 actor bytes and all 12 event bytes. An additional 512 routes covered every category with the dispatch flag clear and set. The default callback ran directly and unrelated handlers were intercepted. Two native 32-bit builds passed 131,072 calls and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,624/5,624 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.
