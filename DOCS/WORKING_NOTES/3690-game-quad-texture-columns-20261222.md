# Quad texture columns - 2026-12-22

## Game slice 129EE0

func_1513DB00 uses the actor byte at 0x73 to select a vertex callback. Table D_80089E1C entry 36 at VA 0x80089EAC (ROM 0x22E96C) points to func_150FDBA0. The callback forwards the actor and signed view to func_1513EDE4, which selects rotated corners in func_1513EAD8.

The callback returns the original vertex pointer, including null. When projection succeeds, the outer two vertices take the horizontal texture coordinate at actor offset 0x124. The two inner entries take the coordinate at 0x128. Both floats truncate toward zero. Only the first texture halfword of each vertex is assigned by this callback.

## Verification

IDO matched all 35 words with one call relocation and no new guards. The private padded object matched production. Guest tests ran 2,048 successful projections and 2,048 null returns with the real projection helpers and a controlled allocator. An additional 512 cases entered through the renderer and checked all 64 vertex bytes with nonzero geometry across four views before func_151462C8. Native 32-bit builds exercised all signed 16-bit view values across 131,072 calls and rejected 16 mutations.

Make preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. The linked recount reached 5,625/5,625 exact with no drift. The 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host port or gameplay test was run.

## Guard inventory

The unchanged retail_word_patches.us.csv contains 92,906 rows across 1,706 converted functions (1,618 Game, 80 Init and 8 Debugger). Of these, 62 functions have one row each. The other 3,919 converted functions have no row in this file. This is a count of CSV coverage only. It does not rule out separate build rules, padding or other matching mechanisms.
