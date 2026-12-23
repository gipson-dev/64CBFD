# Moving emitter update

The only aligned function pointer to func_151342BC is at ROM 0x230788, address 0x8008BCC8. It is the update field of descriptor 0x28 in D_8008B4A8, with a stride of 52 bytes. The constructor func_1513418C allocates this kind. The two-row walker func_151670C0 saves the next node before calling the update. The update consumes one record pointer and has no return value.

The record now names the matrix pair, rate, lifetime, emission kind and signed predicate index. The update can read a live position directly, use an indexed owner matrix or select a buffered matrix. An invalid owner releases the record. A missing matrix marks the segment for a restart. A restarted segment has zero displacement. The constructor still emits the same instructions.

Distance and rate advance a fractional count capped at seven. Each step above one consumes a random fraction, then three coordinate draws if the callback exists. Suppression drains the count without drawing. The saved position and restart flag are updated before the optional predicate and final release. IDO uses the neighboring scatter routine's expression form. Other compilers draw X, Y and Z explicitly to preserve their order.

IDO produced 261 words, a 184-byte frame and 19 relocations. Of the 261 words, 256 match directly. Four guards move the private position pointer from stack offset 0x68 to 0x6C. One reverses the operands of the matrix address addition. Deliberate stale word and relocation tests both failed as expected.

The raw MIPS callback and retail agreed across 1,024 cases covering every combination of six flag bits, including 128 calls through the retail list walker across both rows. Checks included callback arguments, draw order, lifetime, flags, position, count and saved registers. Native 32-bit builds at -O0 and -O2 matched the recorded traces and detected changes to the cap and matrix stride. Tests used controlled transform, RNG, emission, predicate and release helpers. Visual behavior remains untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,831 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 220 remaining assembly functions occupy 183,276 bytes with 81 frames for further review.
