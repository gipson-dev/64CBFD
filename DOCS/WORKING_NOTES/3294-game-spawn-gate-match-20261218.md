# 3294 - Spawn gate

`func_150825C0` checks a 48-byte record, consumes its delay and conditionally forwards it to `func_15082A44`. Even a delay that expires this tick defers the spawn. Slots 0–4 bypass the proximity gate. Flag bits 1–2 select horizontal radii of 650, 1300 or 2750 units. Bit 3 requests a test against every active view. One positive result vetoes the spawn, but the remaining tests still run.

Retail calls at 0x150829AC, 0x150BF8C0 and 0x150BFA34 pass the slot in A0. The first caller passes a pointer in A1 and the other two pass zero. The callee saves A1 without reading it. The definition uses the pointer type of the local caller. The other translation unit still declares its zero argument as an integer. Original type information remains uncertain.

## Match evidence

The 924-byte function at ROM 0xAFA70 uses an 80-byte frame. IDO emits 210 matching words. The 21 scheduled changes move the tick relocation pair from words 40 and 46 to 43 and 47 and preserve branch delays and register choices. All 42 relocation sites passed five link layouts. The first four floats in the shared pool match ROM 0x2416F0. Setting the pool base to D_8009CC30 accounts for the 16-byte shift in jump table references in `func_150829D8` and `func_15083384`. All 30 other functions in the object retain their linked bytes.

Retail, raw C, padded C and private Make each passed 564 cases. Retail and padded code visited 230 of 231 words, missing word 31. Raw C also missed word 57. The native harness passed at -O0, -O2 and -O3 and caught four mutations. Both `func_150A6360` and `func_15082A44` remain placeholders. Tests supply their responses and verify arguments and order. Gameplay still needs validation after provider recovery.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `62fa77c077d44af1ad4c7cb91e28b18b935975e63f41ce437ab2fb61685b27f8`.
