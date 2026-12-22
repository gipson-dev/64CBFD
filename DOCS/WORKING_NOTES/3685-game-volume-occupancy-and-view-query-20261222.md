# Volume occupancy and view query - 2026-12-22

## Game slice CDE80

All five direct calls come from func_150A04D8 in generated_CD860.c. Commands 15 and 16 call func_150A2CA4 at 0x150A07AC and 0x150A07D0. Commands 6 and 16 call func_150A2D84 at 0x150A0594, 0x150A07F4 and 0x150A0874. The existing signed argument and result declarations agree with both definitions.

Both routines strip selector tags and accept equality with the unsigned limit D_800D3094. func_150A2CA4 checks the 16 active bits at D_800D2138 + 0x208 in ascending slot order. Each slot has three 64-bit contact words at D_800D30F0. A two-dimensional access recovers the retail stride without an extra multiply. The function returns the first active slot containing the bit or -1. As in retail, the caller and data must keep valid selector indices within the bitmap.

func_150A2D84 returns 1 for an out-of-range selector. Otherwise it copies six coordinates from the selected view into a temporary actor, duplicates current Y at offset 0x180 and returns the result of func_150A1DA0 with expansion disabled.

## Verification

IDO emitted 56 and 50 matching words with seven relocations each. No guard or build rule changed. The paired build for func_150A11C4 remained in use. The private padded object matched production byte for byte.

The MIPS suite ran 15,360 direct calls and 576 calls through the real command handler. It exercised selectors 0 through 191, every active slot, first-hit ordering, missing contacts, tagged selectors, four views and invalid selectors. Another 3,072 production calls exercised command 16 with contact short-circuiting, both geometry results, the state-3 exclusion and the second record selector. The shift helper was modeled and the geometry call was intercepted to check its inputs and control the return value. Two 32-bit native builds passed 262,144 calls and rejected 16 mutations.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,620/5,620 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The existing source comments reference OGL Notes 640 and 545. No host build or gameplay test was run.
