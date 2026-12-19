# Note 3356 - Actor pose matrix generation

The retail caller `func_1502DF38` supplies a matrix pointer and a slot at 0x1502E458. Its current C stub has no call. The recovered function checks model and animation availability, reserves matrix space, decodes the optional joint mapping and passes the pose to `func_150A81D0`. It then applies animation displacement and advances the matrix count.

## Match

IDO emits the 1,056-byte frame and all 237 instructions. 182 words match directly. The other 55 use expected-word guards. The opening argument moves and animation branch preserve the same paths and delay-slot effects. The mapping loop shares a single 255 sentinel and copies the scratch pointer into the bzero argument register. The remaining changes schedule matrix arguments and allocate floating-point temporaries. All 42 relocation sites passed seven placements. The padder rejected both a stale word at +0x74 and a stale call relocation at +0x1A0. All 37 other functions in the object retained their text and bindings.

## Verification

Retail, raw C output and guarded MIPS agreed on 2,048 cases entered through the retail argument setup and JAL. Eight helpers were controlled. Seven call paths ran and 1,023 cases reached the matrix builder. Native 32-bit GCC at O0 and O2 reproduced 1,908,736 bytes of actor state, animation state, counters, mapping bytes and call order per run. The tests detected changes to displacement scale, playback rate, matrix count and mapping values. They do not validate live rendering or execution through a recovered C caller.

The independent prediction changes only the target slot and its symbol size. It agrees with the isolated and production Make builds on ELF SHA-256 `6d01ee39efc953b7f76a320f989c226611995a918a19e69a623067d0cc7e5930`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,318 / 5,526 (96.24%). Game 4,645 / 4,853 (95.71%).
