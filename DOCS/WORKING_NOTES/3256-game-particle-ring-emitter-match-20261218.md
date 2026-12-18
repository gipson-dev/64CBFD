# 3256 - Particle ring emitter

Recovered `func_150B4294` in `generated_E1280.c`. The secondary particle dispatcher `func_15147740` uses actor byte 0x30 to select `D_8008A23C[7]` at 0x8008A258 and calls through t9 at 0x15147820. The callback returns one. It advances the phase, accumulates emission time, interpolates the speed of successive particles and calls `func_150B5088` when the burst accumulator exceeds one. Catching the tail drops the oldest record.

The emitter, ring tick and burst helper now share a 156-byte owner and 88-byte auxiliary state. The previously known 44-byte prefix retains the tick fields. The 36-byte records now name their angle byte. The helper signature and state access changed in C. All nine neighboring functions retained their compiled code and relocations.

## Verification

- IDO emitted 287 words, a 160-byte frame and eight relocations. After binding, 226 words matched directly. The remaining 61 expected-word guards only rename floating-point registers. The regression test follows register definitions through branches, delay slots, calls and loop iterations, rejects any other bit changes and catches a deliberately altered operand.
- The dispatcher and four helper bodies match retail. Five pairs of links agreed. Across 128 modeled cases the retail, raw C, padded and linked forms agreed on calls, writes and output. Guest execution covered 259 words. The divide trap and conversion fallback paths were outside the tested inputs. The 32-bit native harness passed at -O0, -O2 and -O3 and caught six mutations.
- Mirror and production builds agreed with the independent image prediction across 1,455 objects. All 5,947 other slots and 189,088 protected bytes stayed fixed with zero symbol reordering. Production ELF SHA-256 is `9a268f94a414f90c4fd4c7e2497ea8650b9686f934c0eb55d7ad36d99deed238`.
- The sibling recompilation configuration already lists this function. No PC port changes or gameplay and hardware tests were performed.

The recount gives 5,220 / 5,527 overall (94.45%) and 4,547 / 4,854 Game (93.68%). Another 31 matches reach 5,251.
