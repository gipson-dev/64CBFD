# 3215 - Owner trail update

`func_1518BD60` stores a record and channel index at state offset 0x48. In `func_15147EB8`, mode 5 selects `func_1518C0B8` through the pointer at 0x8008A3F4. The call at 0x15147EE8 passes the trail. A missing, inactive or reused owner returns zero.

The callback integrates local offsets, rotates them by the normalized horizontal direction and positions the points relative to the selected attachment. A zero direction skips normalization. While space remains it appends a point and distributes phase over the ring. At capacity it adds the attachment's horizontal velocity and switches to mode 3 if any bit in 0x17 is set, otherwise mode 2.

## Match evidence

- The old three-word placeholder is gone. IDO emits 289 words with a 96-byte frame. Five guards insert one scheduling nop after compact offset 0x168, adjust the displacements at 0x54 and 0x140 to preserve both destinations, and swap independent mode constants at 0x420 and 0x424. The padded 290 words and four delta-time relocations match assembly at five link layouts.
- Both compact and padded comparisons preserve the eight neighbors and the constant pools. The separately rebuilt previous owner also retained its SHA-256.
- 384 MIPS cases entered through the real dispatch sequence. Retail, compact, padded and linked runs agreed on returns and ordered public writes. Coverage reached 284 of 290 retail words. Native 32-bit C passed the fixtures at -O0, -O2 and -O3 and rejected six mutations. Gameplay and hardware remain untested.
- Private and production Make matched the independent image prediction. All 1,455 objects were checked, 5,947 other named functions stayed fixed and all 189,088 protected bytes matched. Production ELF SHA-256 is `69453174d74a69522910ecec84dd633b1554d17961f3e7ec27f6df777ab7634a`.

The recount gives 5,179 / 5,527 overall (93.70%) and 4,506 / 4,854 Game (92.83%). Another 72 matches reach 5,251.
