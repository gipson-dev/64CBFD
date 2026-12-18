# 3271 - Text window constructor

## Behavior

`func_1516A7B0` in generated_197C20.c allocates a 0x74-byte window record. On success it selects the low or high text bank at ID 256, or uses the direct request in argument five. Direct requests retain their duration and split text on 0xBD. Bank requests halve their unsigned duration. The window takes the maximum width and height across segments, applies margins and scales, and selects the first segment. Allocation failure returns null.

Retail calls at 0x150248D4 and 0x15080BC0 pass six arguments. Both callers remain unfinished. The tests supplied controlled results for the external helpers, including the unfinished measurement routine `func_150428D4`. No visual gameplay check was performed. The sibling recomp_scene declares the function separately and received no edits.

## Verification

The US Make rule selects the IDO -Wo,-rege,3 output for this function alone. Seven neighbors differed under that setting, so all eleven neighbors retain their original compiler output. The frame is 88 bytes. Of 176 words at ROM [0x197C60, 0x197F20), 167 match directly. Three expected-word guards move the bank comparison across the direct-request branch and adjust its displacement. Six move three private measurement slots down by four bytes. All 15 relocation sites agreed across five link layouts.

The 120 guest cases covered all 176 instructions in retail, raw C, padded and linked code. Native 32-bit GCC passed 120 cases at -O0, -O2 and -O3 with six negative controls. The native direct-text path used the recovered splitter with at least one segment.

Both Make builds matched the independent image prediction including five reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `c9c7026fcd1ae9ebb8a1af83fb1f7f6fee43c65209abe0362d2bedbf75b8c7cd`.
