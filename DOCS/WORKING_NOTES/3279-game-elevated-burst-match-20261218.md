# 3279 - Elevated burst

## Behavior

`func_150701F4` and `func_1507D754` call `func_151C9740` at 0x1507020C and 0x1507D850. Both pass slot 255 and context 1. The recovered function takes a 32-bit actor address. A native port with wider pointers needs an address mapping.

The burst starts 135 units above the actor. Either sign of zero at actor offset 0x2D8 enables the ground probe and actor state call. A flagged hit anchors the ring to the contact point. Nonzero offsets skip the probe and state call, then select `func_151C9AC0` after sound 0x60D. Both paths truncate the elevated coordinates for the positional sound. Host builds sequence the random draws explicitly.

## Verification

IDO emits 152 of 224 words directly. The 72 guards restore the 152-byte frame from 160 bytes, adjust local and spill offsets, schedule position stores and exchange t6 and t7. All 18 relocations stayed in place across five link layouts. All 45 neighboring routines were unchanged.

The ROM, raw object, padded object and private Make image agreed on 128 cases with modeled providers. They exercised 220 instructions. The four unsigned conversion fallback instructions require a negative value while the draw yields 200 through 255. Native 32-bit GCC passed at -O0, -O2 and -O3 and detected eight mutations.

Private and production Make matched the independent ELF prediction. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `53416814a5d235ac99581076cba720d38607f7599024d9e4c53aed228a1799d7`.
