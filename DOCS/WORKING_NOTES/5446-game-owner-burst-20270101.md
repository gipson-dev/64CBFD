# Owner burst emitter drops seven guards

From c96df7e83, [func_150F2D14](../../conker/src/game/generated_11FF10.c#L210)
widens the unsigned owner state byte to u32 for the nonzero test.
All 256 values retain the same truth value. IDO now assigns the retail
registers throughout the state update. The equality branch at 0x9C
still compares the same two registers in reverse order. Its guard now
checks 0x11220008. Twelve scheduling guards remain at 0x1EC through
0x218. The compiler matches 275 of 288 words directly.

[The verifier](../../scripts/verify-owner-burst.py) checks the current
source, 25 relocation sites including the 58.14f literal, and the linked
retail slot. The guest tests compare 7,800 public packet cases and 56
floating-point edge cases. The fitted image matches all 3,768 tested
fault prefixes. The raw image still diverges at access cut 44.
Native O0 and O2 each passed 960 cases with eight negative controls
across both profiles. These tests use modeled providers and make no
hardware or gameplay claim.

The other 11 compact function bodies were unchanged. The private link matched the production ELF and binary. Targeted Make
preserved 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The complete US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
