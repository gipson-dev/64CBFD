# 3276 - Timed flight callback

## Behavior

`func_15149264` dispatches through D_8008A4C0 at 0x151492E8. Entry 104 at 0x8008A660 holds `func_150DE7C0`. The callback decrements a signed halfword timer and emits only on a negative result. It chooses kind 0xBE or 0xBF, samples two endpoints, scales the normalized motion and computes a horizontal side vector. It consumes another random draw before assigning fixed dimensions. Successful creation copies 40 bytes to child offset 0x110. Both outcomes reset the timer to 200 through 400.

## Coincident endpoints

`func_15145128` returns zero without writing its outputs for a zero vector. Retail still uses the inherited velocity and length. The first draft matched 180 words directly but shifted the local storage relative to the incoming stack pointer. Ten coincident-endpoint cases with a successful allocation exposed different payload bytes. That draft was rejected.

The selected layout keeps each local at its retail address relative to the incoming stack pointer. All 128 cases matched across retail, raw, padded and linked MIPS with distinct values seeded in each stack word. The native harness explicitly supplies the equivalent inherited values. It does not show that an arbitrary native stack will contain them. A host port needs an explicit policy for coincident endpoints. The endpoint provider `func_1514470C` is still nonmatching and was simulated in these tests. Gameplay remains unverified.

## Build evidence

At ROM [0x10BC70, 0x10BF7C), IDO emits all 195 words. Of these 116 match directly. The 79 expected-word guards adjust 64 local offsets for the eight-byte frame reduction, two frame adjustments, three references to the saved emitter pointer and ten floating-point register assignments. One guard retains the low relocation for D_800A0D5C. All 24 relocation sites matched across five link layouts. All eight neighbors were unchanged.

All 195 instructions were exercised. Native 32-bit GCC passed at -O0, -O2 and -O3 with six deliberate changes detected. Private and production Make matched the independent ELF prediction with two reordered symbol entries. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. SHA-256 `72e04abc6d1a6017f423e37a959d8039d07cf015144c76cd0002217b066b789a`.
