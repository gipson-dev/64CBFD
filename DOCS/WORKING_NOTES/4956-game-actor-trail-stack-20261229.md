# Game actor trail length stack slot

[shapeActorTrail](../../conker/src/game/generated_204660.c#L430) trims a trail to 80 units, updates the phase and fades the tail. Declaring total before previous moves the length spill and reload from SP+0xA8 to retail SP+0xAC. Only bytes 471 and 495 in the raw code changed. All 13 relocations, the 184-byte frame and 22 neighboring functions were preserved.

## Verification

- Run `python3 scripts/verify-actor-trail-shaping.py` in the US build environment to check the two instructions, 68 remaining guards, 253 linked words and callback slot 4 at 0x8008A294. The retail table entry is at ROM offset 0x22ED54.
- The private run used the record ring shaping tests with the new raw object, fitted code and retail bytes. It passed 1,861 MIPS cases and 48 connected cases with the original dispatcher and helpers. The main cases reached 248 of 253 words. The 84 separate conversion cases covered the four missing unsigned conversion instructions. Word 74, a conditional delay slot for zero segment length after exceeding the length cap, remained unexercised. The 66 fault prefixes apply to retail.
- The native 32-bit O2 harness passed 155,964 cases with memory canaries. Floating-point exception behavior on hardware and gameplay were not tested.
- Sixteen GNU link rebases passed. All 1,475 fitted objects were unchanged. Independent and production ELF files agreed byte for byte. The recount confirmed 5,919 converted matches with zero drift. The 67,108,864-byte US ROM retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
