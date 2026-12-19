# Note 3376 - Actor particle emitter

The pointer at 0x8008603C (ROM 0x22AAFC) selects `func_150B19E0`. The callback updates state flags, conditionally copies the player's X and Z coordinates to the actor's previous position and smooths the actor offset toward zero or -20. It rereads the selector after the state helpers. With an active selector it emits a particle when the low byte of the random value is below 40.

The unsigned remainder is computed before multiplying by the actor scale. The final random byte is widened before the fixed-point divisions. The packet layout keeps the retail gaps. Only the fields written by the emitter have defined values. The consumer copies 56 bytes. A future port should check which gaps it reads.

## Verification

The 968-byte function at ROM 0xDEE90 and its eight bytes of trailing padding match without any expected-word guards. The independent prediction accounts for the function and its size plus seven reordered entries in the symbol and string tables. No symbol addresses changed. Private Make and production agreed with the prediction at SHA-256 `e702bbee798175d0fb9cccbb137030951535495816c9a83f9d75d4c4bf4d388f`. The checks preserved all 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes.

The guest comparison used retail RNG and trigonometry code and the 65-entry lookup table. All 768 cases matched, including 73 particle emissions. The native 32-bit harness compared the actor fields and initialized packet fields at -O0 and -O2. Other helpers were modeled at call boundaries. Tools commit `3d0ba78e` checks the installed callback pointer, full slot, absence of guards, speed and tick thresholds, random gate and packet contents. These checks do not establish runtime visuals.
