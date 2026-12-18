# 3210 - View direction

`func_1501B320` skips disabled views. It selects the blend factor from the camera state and the shared view gate word. It converts pitch to a signed angle and smooths heading using the shortest angular difference. A second comparison limits heading lag to 90 degrees. Both wraps use one correction per side. The routine scales each direction component by 127 and truncates it to a signed byte.

The matched wrapper `func_1501B640` forwards its view argument at 0x1501B648. In the original `func_15128CB0`, the call at 0x15129750 clears the argument in the delay slot. That caller still differs in production.

## Match evidence

- The C body emits 200 words with a 72-byte stack frame. 120 words match directly. The 80 expected-word checks account for floating-point register assignments, the heading spill at sp + 40 versus sp + 36 and instruction scheduling. The direction buffer address relocations move with their instructions. No instruction is inserted or dropped. Branches and calls remain in place.
- A private comparison followed floating-point inputs to their definitions over 487 possible control-flow paths, including delay slots. It checked the operation and register roles after reordering words 79 and 82 and the final group at words 171 through 191. Some paths are mutually exclusive at runtime. The padded object agrees with assembly at all 26 relocation sites and five independent link layouts.
- In 2,560 MIPS cases, the original, raw, padded and linked forms agreed on writes and call arguments. The tests exercised 198 of 200 words and used the retail angle helper. Sine and cosine were simulated. Native 32-bit replay at -O0, -O2 and -O3 passed and six mutations were detected. Gameplay and hardware behavior remain untested.
- Private and production Make matched the predicted ELF. The two neighboring functions, all 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- Production ELF SHA-256 is `444849c3f7a1f5c7f4b42f62def11a5962304b2f26c022e9bed567cfd9e3a6f5`. Private archive `direction-qualified.zip` has SHA-256 `0e0c86058aab39b01e8a4707cdb551b7a30bf585d53794d216e090cba4584d95`.

## Handoff

The recount gives 5,174 / 5,527 overall (93.61%) and 4,501 / 4,854 Game (92.73%). Init and Debugger remain exact with zero address drift. Another 77 matches reach 5,251.

`func_1501B660` occupies 304 words in the same source file. Its two retail calls are at 0x15061F58 and 0x15062198 in `func_15061B4C`. Check both argument sequences before changing the placeholder. `func_15128CB0` remains open with two distinct unmatched helpers.
