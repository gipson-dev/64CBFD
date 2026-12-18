# 3312 — Path steering

In `conker/src/game_83300.c`, `func_150611E8` replaces a zero-return stub with a void routine taking an actor and path index. Its caller `func_15059444` ignores the result. The two outgoing calls target `func_1505A630` and `func_150593C4`. All three routines and their relevant call sites match retail.

The scan skips paths shorter than three points. It uses truncated signed coordinates and keeps the first point on ties. Endpoints stop the update. Above a squared distance of 28,000, the closer neighbor determines the segment. The next point supplies speed, with zero interpreted as eight. The factor is capped at one. An attached object receives the heading with bit zero set when speed exceeds 20.

A typed pointer table and block-local differences reproduce the four-way unrolled loop and 56-byte frame. IDO emits 253 words, 219 matching directly. The other 34 guards commute an equality comparison, adjust temporary registers and reuse the live actor argument in place of a redundant reload. One guard involves a relocation. All 12 relocations matched in five paired link layouts. The other 88 object routines were unchanged.

512 cases compared raw and padded MIPS with retail, including 255-point paths, missing attachments and speed thresholds. Coverage reached 250 of 253 words. The unsigned speed cannot enter the negative conversion correction at words 207–209. Independent GCC i386 builds at -O0 and -O2 reproduced 14,336 bytes of callback and attachment results. The helpers were simulated. Gameplay, extreme coordinate overflow and 64-bit portability remain unverified.

Independent prediction, private Make and production agreed on ELF SHA-256 `ce12ab4ce8ce0c421467ede598b22fa19a0dcdb9efb8624db0e805962a1d8456`. All 5,947 other routine slots, 1,454 other objects and 189,088 protected bytes were preserved.
