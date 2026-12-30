# Game actor hit angle store

[createActorHitEffect](../../conker/src/game/generated_1E73B0.c#L2192) clears the last angle component before assigning the shape fields. IDO now emits the retail store at offset 0x88 directly. Only raw words 34 through 37 changed. The 200-byte frame, eight relocation sites and other 56 functions in the object stayed intact.

[The store verifier](../../scripts/verify-paired-attachment-stores.py) checks that the ten descriptor writes cover separate floats at frame offsets 0x44 through 0x68. The remaining nine guards cover eight reordered stores and the existing equivalent matrix pointer register choice at word 106. The raw store order can still differ if interrupted during initialization.

## Checks

- Guest tests reached all 122 words in 728 cases across three instruction streams. Two incoming call sites passed 336 cases. The retail and normalized streams passed 299 access cut pairs and 227 sparse pairs.
- Native tests passed 876 cases per profile at O0, O2, O3 and LTO for 3,504 executions.
- Eight raw and eight fitted rebased links passed. All 1,475 production objects stayed byte-identical. The private and production ELF files matched. The complete 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
