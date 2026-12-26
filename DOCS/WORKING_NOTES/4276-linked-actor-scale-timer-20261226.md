# Linked actor scale timer

## Game

`func_150F3214` (`updateLinkedActorScaleTimer`) is the callback at 0x80089D50. [Note 1507](1507-actor-scale-timer-restoration-and-match-20261017.md) covers the original recovery. The callback checks its owner, epoch and model, transforms the position and updates both scale fields before computing quadratic decay and advancing the timer.

Putting the multiplier before the square root and reading elapsed time once recovers both multiply instructions. Splitting the elapsed read and byte assignment onto different lines changed words 33 and 34 (zero based) in the full IDO build. The source comment records why they share a line. The callback ABI, scale store order and timer reload are unchanged.

## Verification

- `python3 -B scripts/verify-linked-actor-scale-timer.py` checks all 90 raw words and five relocations, linked Game code and data, and the ROM callback pointer. The 40-byte frame remains intact.
- The model covered all 90 words across 2,688 core cases, 50 alias and call-home cases, 36 floating-point edges and two early exits with inaccessible later fields. The transform is a test double. No hardware floating-point claim.
- The native 32-bit driver passed 1,536 cases each at -O0 and -O2. Removing one elapsed factor failed both controls.
- All 11 compact neighbors retained their instructions and relative relocations. Focused production Make preserved 1,475 object hashes, ELF, map, binary and progress. Existing duplicate recipe warnings remain.
- All 5,919 linked C functions match without drift. The assembly inventory remains 132. The independently verified US ROM is 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,271 guarded functions use 92,636 rows. Game has 1,204, Init has 61 and Debugger has six.
