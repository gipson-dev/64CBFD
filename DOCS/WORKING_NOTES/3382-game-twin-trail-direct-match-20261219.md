# Note 3382 - Twin trail update

## Recovery

Replaced the zero-return stub in `conker/src/game/generated_11C2B0.c`. The callback pointer at 0x80089D2C references 0x150EF38C. The constructor `func_150EEF80` initializes the shared payload at offset 0x110. Field names describe observed behavior. The original names are unknown.

The callback validates the attachment, updates direction and length, pulses width and alpha, and controls light visibility. Trace hits of at least two trigger a color change and event 0xA0038.

## Verification

IDO -O2 -g3 produced all 254 words directly for ROM [0x11C83C, 0x11CC34). No guards or build profile changes were needed. Isolated and production Make matched the predicted ELF `4d6e9cc9cf389f9ed35c0d323680ddde85a2a7941ecb70fd92541b3186b7a09a`. The audit preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Tools commit `41767f5d` checks the slot, callback pointer, constants and 1,296 guest cases. The same cases passed native 32-bit builds at -O0 and -O2. Guest coverage reached 232 of 254 words. External helpers were modeled. Gameplay and hardware remain untested.

Total 5,336 / 5,515 (96.75%). Game 4,663 / 4,842 (96.30%). All 179 remaining differences are in Game.
