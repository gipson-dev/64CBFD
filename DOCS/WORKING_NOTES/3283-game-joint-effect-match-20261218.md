# 3283 - Joint effect

## Behavior

`func_15070760` and `func_15070794` pass sides zero and one, channel 255 and context 1. Their calls are at ROM offsets 0x9DC2C and 0x9DC60. The routine rejects a missing owner, a side above one or a missing matrix array.

The first transform produces two points whose difference gives the ray. A second transform uses joint 2 or 4 to place the effect. A hit adds a random horizontal offset and aims from the joint to the adjusted hit. A miss retains the ray direction. The function returns the first submission result after issuing both secondary effects, even if the first returned null.

Each random draw is sequenced in C. Retail consumes a discarded integer draw before the primary submission. The angle and spread share storage at different times, as do the speed and size. This keeps the 272-byte frame and avoids a dependency on argument evaluation order.

## Verification

The C object emits 196 words directly. The 129 guards cover register allocation, scheduling and temporary stack slots. Twelve guard rows involve relocations. All 45 relocation sites passed five link layouts. Both neighbors stayed unchanged.

The ROM, raw C object, padded object and private Make image agree across 67 cases. The guest reached 324 words. Word 133 duplicates the miss-path delay slot at word 95 and follows an unconditional branch and its delay slot. No branch targets it. Native 32-bit GCC passed at -O0, -O2 and -O3 and detected five mutations. These are call-boundary tests with modeled providers. `func_150AC9C0` remains unmatched and visual acceptance is open.

Private and production Make matched the independent ELF prediction. There were 44 changes in symbol table ordering. All 5,947 other named functions retained their addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `9725ee04aac4993db3416343aacbb466bde6033bde5f83c1de2178dc5bbb19b4`.
