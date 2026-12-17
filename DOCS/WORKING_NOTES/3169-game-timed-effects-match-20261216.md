# 3169. Timed effect descriptors at func_150AF7C4

2026-12-16

The slot 75 callback in `generated_DC6B0.c` now matches all 268 words directly from C. The previous zero-return stub differed in 260 words. All 18 slots in the file now match retail. This adds one exact C function and leaves the conversion count unchanged.

| Section | Exact / converted | Address drift | Different |
| --- | ---: | ---: | ---: |
| Total | 5,133 / 5,527 (92.87%) | 0 | 394 |
| Game | 4,460 / 4,854 (91.88%) | 0 | 394 |
| Init | 492 / 492 | 0 | 0 |
| Debugger | 181 / 181 | 0 | 0 |

Another 118 matches reach the 95% threshold of 5,251.

## Why the callback has two timers

`func_15149264` invokes `D_8008A4E8[75]` at `0x151492B0` with a pointer to the record header. Entry `0x8008A614` points to `0x150AF7C4`. The dispatcher ignores the return value.

The callback subtracts `D_800BE9E4` from each signed halfword and tests the stored value. Zero waits until the next decrement. A negative value triggers a call to `func_1515548C`. Each descriptor limits its lifetime to the signed lifetime at record offset `0xE`.

| Timer offset | Factory callback | Reset interval | Behavior |
| --- | ---: | ---: | --- |
| `0x28` | 6 | 45–85 | Draws four motion values, consumes a fifth float draw, and copies the 16-byte motion packet to offset `0x70` on success. |
| `0x2A` | 0 | 3–13 | Reloads the frame step, draws the position and shared scale, and chooses a resource through `func_151D8E6C`. Two separate random draws set flag bits 2 and 4. |

Both paths reset their timers even on allocation failure. The tests allow the first factory call to change the second timer, frame step and record lifetime.

## Match evidence

- The US ROM interval is `[0xDCC74, 0xDD0A4)`. IDO emitted a 264-byte stack frame and 28 relocations. Two named temporaries preserve the random draw order and the retail spill location. Neither the Makefile nor the guard ledger changed.
- Both padding tools and the original assembly agreed in 12 GNU links at four placements. The existing constant pool at `D_8009F7B8` includes the two additional floats at `0x8009F7D0` and `0x8009F7D4`.
- Raw and retail streams each passed 913 model cases covering every word, 192 dispatcher cases and 1,536 cases with the original random generators, resource selector, factory and copy routine. The allocator was simulated. Another 310 paired access faults agreed on public memory, calls and floating-point status up to the fault.
- The 32-bit SDK harness passed 265 cases at each of `-O0`, `-O2` and `-O3` with strict aliasing and UBSan. Tests compare defined fields after converting the big-endian vectors to native byte order. Ten source mutations and 14 instruction mutations were detected.
- Both the isolated and installed suites passed 399 tests. Shared checks passed in both tool environments with 11,431 unchanged dependencies fingerprinted.
- The isolated build, independent assembly link, complete image prediction and production ELF agree exactly. All 812 changed bytes are accounted for, including 810 code bytes and 2 symbol size bytes. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes stayed fixed.

Production ELF SHA-256 is `a10cd67f91413f374becf33224986c736a58ceddc12d98f8012fe8c629ac4a7c`. Private evidence archive SHA-256 is `e2cf5cfd1a59c5b77d8b39e809e27408cfa0edee1dc88b402c48c91a0484e591`.

## Host applicability and next step

The sampled host source still has an empty callback. Its use in the active host build remains unverified. No host files, Release artifacts or saves changed. Gameplay and hardware behavior remain unverified.

The next candidate is `func_150EAB10` in `generated_117490.c`. Confirm the slot 44 binding and reconstruct the two input structures passed to `func_151602C0`.
