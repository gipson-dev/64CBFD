# Endpoint impact burst

Recovered func_151C577C in generated_1F2730.c. The aligned US scan found one direct call at 0x151377BC in func_15137610 and no entry pointer. The caller passes three vectors, three enabled switches, a slot and a context. Retail byte loads at stack offsets 0x1A7, 0x1AB and 0x1AF support the three u8 switches in the updated caller declaration.

The initial basis query can reject the burst. Otherwise the start gets a flash. Switch two emits 5 to 7 radial particles and advances the random generator once after the last scale draw on each iteration. Switch one emits 5 to 10 forward particles at the other endpoint. Switch three submits 3 to 9 packets and copies a four-byte extra only if allocation succeeds.

## Packet layout and compiler match

The factory copies the whole 0x70-byte packet. The emitter leaves offsets 0x5C through 0x5F and 0x66 through 0x6F untouched. Reusing the adjacent particle definition and sharing the magnitude temporary restored the retail stack layout. The packet begins at sp + 0xBC, the extra at sp + 0xB8. The raw IDO body matches 415 of 446 words with the original 408-byte frame and 51 relocation bindings. The remaining 31 guards cover constant loading, scheduling and register allocation. There are no word insertions, omissions or compiler flag changes. Total guards now number 95,090.

## Verification

Private tests in conker/build/asm-3912-private compared retail, raw and padded MIPS for 384 cases, including 128 through the actual caller and 256 covering all eight switch combinations. Modeled helpers exercised basis rejection, random draws, both allocation outcomes, packet fields and extra writes. Varying the initial stack fill checked every retained byte. Native 32-bit tests matched the 735,668-byte trace of defined values at -O0 and -O2 and caught flag and motion mutations at each level. Visual behavior remains untested.

All 1,475 objects, the ELF, map and 189,088 Game data bytes stayed identical. All 5,857 converted functions match. The independent 67,108,864-byte US ROM check passed with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The audit verified 541 original slots, with 194 remaining in assembly totaling 152,240 bytes and 57 frames for further review.
