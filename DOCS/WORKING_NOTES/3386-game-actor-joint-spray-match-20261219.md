# Note 3386 - Actor joint spray

## Recovery

Replaced the placeholder in `conker/src/game_DBA60.c`. The callback pointer at 0x8008A4C0 (ROM 0x22EF80) selects the emitter. No direct JAL was found. The routine validates the attachment, reads a joint position, emits 12 to 20 spray requests and submits a white particle. The actor's bits 5 and 6 at +0x184 select the spray opacity.

## Verification

The IDO body and retail slot each span 259 words at ROM [0xDBC40, 0xDC04C). Ten rows bind the five float constants at 0x8009F774. Four restore the model register and branch delay. The remaining 34 normalize the final packet schedule and temporary registers. Comparing the expressions stored at each packet offset gave identical widths and values. The constants match the 20 bytes at ROM 0x244234.

Isolated and production Make reproduced the predicted ELF `d76f1972857537b3e38342d7f500dd6f585d3bafb04fabacddd4d7a8f7069aac`. Five symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Tools commit `55d3819d` checks the retail slot, pointer, constants, helper sequence and submitted fields. All 360 cases passed against raw IDO and final guest code and native 32-bit builds at -O0 and -O2. Both guest versions reached 258 instructions. The remaining divide-by-zero trap is unreachable with divisor 51. External helpers were modeled. Gameplay and hardware remain untested.

Total 5,340 / 5,515 (96.83%). Game 4,667 / 4,842 (96.39%). All 175 remaining differences are in Game.
