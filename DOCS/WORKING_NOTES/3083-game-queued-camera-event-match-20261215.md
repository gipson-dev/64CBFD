# 3083. Queued camera event setup and completion

15 December 2026

## Result

[generated_C3E20.c](../../conker/src/game/generated_C3E20.c) now implements `s32 func_15096A68(s32 index)` in place of the zero-return placeholder. The US slot spans `0x15096A68` through `0x15096D07`. All 168 words match after 12 [guard rows](../../conker/retail_word_patches.us.csv). IDO 5.3 emits 167 instructions with a 48-byte frame and 29 relocation sites.

The existing event scanner at `0x15096D48` passes a slot index and stops when an active event returns nonzero. Its full 28 words match. Retail also calls this function from `func_15096D78` at `0x15096F28`. That caller remains a stub. The three outgoing calls target the verified command queue helper `func_1512D560` at `0x15096B94`, `0x15096BA8` and `0x15096C94`.

## Behavior

- State 1 saves the selected view's value at offset `0x2C0`, marks it busy and builds the setup from the signed coordinates and three floats of a 24-byte point. It queues commands 5 and 7 in order. Flag bit 0 controls the actor byte and bit `0x200`. The function truncates the scale, selects state 2 and returns one.
- State 2 subtracts the unsigned tick byte from a signed 16-bit timer. Zero health forces completion. A positive remaining timer returns one. On completion, it restores offset `0x3A4`, queues command 6 unless flag bit 1 suppresses it, then checks bit 0 again before changing actor state. It clears the timer and state, restores the saved value and returns zero.
- Other states return one. The existing scanner skips inactive slots. The queue has three 36-byte records, consistent with the 108-byte clear. The offset-based field names leave the physical meaning of those camera values open.

## Match evidence

Seven expected-word checks cover the point index, byte offset and base register allocation. Two branches skip the extra word in the start path. Three further checks move the success constant to the branch delay slot, keep the state store before the branch and leave a NOP after the floating-point transfer. All 57,340 previous guard rows remain intact. The 49 negative checks exercised expected and replacement instructions, relocation descriptions and the delay-slot insertion.

The two padders agree on the target and all seven function payloads. The layout-only tool omits interior label declarations. Substituting its target into the original complete assembly retained the labels and reproduced the exact production object. Fifteen GNU links covered five placements, including signed low-half carry boundaries. The six neighboring payloads, normalized pools and all 1,454 other objects stayed fixed.

[Camera event tests](../../tools/tests/test_game_camera_event_step.py) compared retail, compact IDO, padded MIPS and native 32-bit C across 270 cases. These cover all slots, default exits, expiry, signed wrap, health, flag combinations and callbacks that replace the actor or change flags and saved values. The bounded guest checks call arguments, writes, return values and stack restoration. Both runs passed 70 focused tests and rejected 15 behavior mutations. The shared tools audit checked 11,353 unchanged dependencies and fixtures. The dirty sibling checkout was preserved.

The ordinary production build, private Make build and independent whole-image prediction agree. Of 537 changed ELF bytes, 535 are in the event slot and 2 encode its symbol size increase from 16 to 672 bytes. No symbols moved. The other 5,947 named functions and 189,088 protected data bytes stayed fixed. All seven whole-image negative checks fired. A subsequent dry run requested zero compiles.

- ELF SHA-256 `e933660ac37c68f3913dbfc106fba0c55a2754332e915727f3975cdca2966f0c`
- Private evidence archive SHA-256 `9b3d7d63d65ce79a9d0ee3aff72c2108d5c38f37d59585fdedc2d7494c494990`

## Status and follow-up

The linked result is **5,045 / 5,527 (91.28%)** total and **4,372 / 4,854 (90.07%)** Game. Init stays at 492 / 492 and Debugger at 181 / 181. Address drift is zero. Of the 482 remaining differences, 206 more matches reach the 5,251 threshold.

The sampled PC-port generated output contains empty bodies for this event function, both callers and the command helper. Its relationship to the active host binary is unverified. This work makes no host, Release, save, runtime or hardware claim.

Next inspect `func_15049EDC` in `generated_770F0.c`. Retail calls `func_15048360` once and `sinf` three times. Its single direct caller still differs. The 153-word target has 136 differences and receives no credit here.
