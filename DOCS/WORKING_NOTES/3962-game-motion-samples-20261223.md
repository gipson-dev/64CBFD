# Motion sample interpolation - 2026-12-23

Converted func_150D8FAC in conker/src/game/generated_105FC0.c. The second callback table in func_15147740 dispatches index 1 to this routine. A state change or zero health starts the 40-tick fade. An inactive or reused owner returns zero to request removal. The two decisions are independent.

The initializer func_150D8B88 seeds both positions, the velocity, scale and sample budget. The callback integrates each 36-byte sample with its remaining time and advances the oldest index on collision. Exactly one pending sample does not emit. The fractional remainder and interpolated pose carry into the next update.

## Verification

- Raw IDO produced 288 words, a 0x110-byte frame and 20 relocations. Of those words, 279 match directly. Three guards select the retail pending-count register and six move three paired floating-point saves and reloads. The padded object matches the original exactly.
- scripts/verify-150d8fac-motion.py runs 360 cases per image through the retail dispatcher, covering owner validity, scale limits, exact threshold, repeated wraps and a full ring. It compares raw IDO and linked output against retail. The vector provider and removal endpoint are simulated. The integrator and fade routine run directly.
- A private 32-bit C harness passed at -O0, -O2 and -O3. It rejected changes to the threshold, alpha and count correction at -O2.
- The targeted production build retained all 1,475 object hashes, the ELF, map, both binaries and 189,088 protected bytes. Only this function changed language in the progress rows. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 5,896 converted functions match after linking. There are 4,107 without guards and 95,775 guard rows overall. Remaining assembly totals 155 slots and 114,700 bytes, including 19 Game frames for review. No host-port change or gameplay claim.
