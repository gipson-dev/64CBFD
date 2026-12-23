# Record effect constructors and callback argument

The last two assembly bodies in game_40490.c now compile directly from C. Both return paths preserve the retail behavior on allocation failure. The aligned Game scan found no direct JAL to either constructor.

## Effect 0x3C

The US pointer at offset 0x2279A4 is D_80082ECC[6]. The record byte at 0x17 selects this callback in func_1501396C. func_150151D4 marks the record, converts five signed halfwords to floats, loads the -10000.0 sentinel from D_800966B4 and queries the spatial leaf. On success it copies a 72-byte packet to the effect at offset 0x28. The retail copy includes untouched stack bytes. It returns one even if allocation fails. Ordering four zero stores from the end of the packet back toward its beginning reproduced the last four instructions that differed.

## Effect 0x3D

The US pointer at offset 0x227A30 is D_80082F70[0]. The dispatcher func_15015300 reads the signed selector at 0x1C. Its retail indirect call preserves the incoming record in a0. The old void argument list lost that dependency in C. The table declaration and invocation now pass the record explicitly, as required by both func_15015354 and the second entry func_1500EE94. All 21 dispatcher words remain identical.

func_15015354 transforms the four corners of a rectangle, computes the directed edge vectors including the closing edge and stores the spatial leaf. The successful allocation receives the 116-byte packet at offset 0x28. This callback is void. The dispatcher supplies the success value.

## Verification

IDO reproduced 75 and 188 words with 128-byte and 320-byte frames and six relocation sites each. No word guards were added. The project total stays at 95,476. The two callbacks and dispatcher matched their original object words and relocation bindings before padding.

Private tests in conker/build/asm-3920-private compared 512 combined cases on retail, raw and padded MIPS, half through the retail dispatchers. The tests varied signed coordinates, stack fill, spatial leaf and allocation outcome. They compared 106,496 bytes of full record and destination snapshots. Native 32-bit tests at -O0 and -O2 matched the 81,408-byte trace of helper arguments and defined fields and detected mutations to a flag and an edge calculation. Matrix, lookup and allocation helpers were modeled. Native tests exclude unspecified stack bytes. No gameplay or visual test was performed.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,866 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 assembly slots, 185 remain totaling 143,324 bytes with 48 frames for review.
