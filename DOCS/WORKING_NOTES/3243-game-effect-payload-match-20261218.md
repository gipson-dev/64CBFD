# 3243 - Effect payload

Recovered `func_1514B8E4` in `generated_176A00.c`. The function fills a request with a start point and an endpoint 100 units higher. A lifetime of -1 selects 300. The optional offset defaults to zero. The allocator receives 80 extra bytes and a random variant of 2 or 3. Only a successful allocation receives the payload at offset 0x110.

## Caller and compiler checks

- The 18-argument interface takes a signed halfword lifetime and a word-sized tag. The tag is narrowed when stored. Declaring it as a byte emitted LBU instead of the retail LW. Updating the declaration in `generated_1D4E00.c` preserved all 23 compact function identities and the complete padded object.
- The direct caller `func_151A9634` matches retail and appends another eight bytes at 0x160. The second caller `func_1518F8E0` remains a placeholder. Its JAL and delay slot were checked from retail only. No caller received new credit.
- IDO emitted all 201 words with a 248-byte frame. The 20 ledger rows bind ten HI16/LO16 pairs to D_800A5860 through D_800A5884. No instructions required scheduling changes. The combined pool check verifies 28 earlier radial burst bytes, 40 new literal bytes and 12 alignment bytes. Six changes spanning both ranges and padding were rejected.
- All 35 neighboring functions stayed fixed. Five pairs of links matched. The 128 guest cases entered through the two retail call sites with modeled helpers, exercised all instructions, and checked the descriptor fields and payload. As in retail, the descriptor leaves bytes 06–07 and 4C–53 untouched. The native 32-bit tests passed at -O0, -O2 and -O3 and caught six deliberate mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. Thirteen symbol table entries changed order. All 5,947 other function addresses and bodies and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `78ebbae3790bd672b3d2c176b12626392f3b07df73a38f5ec6235d3d17bb8840`.
- The sibling port already registers this 0x324-byte slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,207 / 5,527 overall (94.21%) and 4,534 / 4,854 Game (93.41%). Another 44 matches reach 5,251.
