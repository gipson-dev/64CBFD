# 3316 — Animation sound dispatch

The void handler in `conker/src/game_981E0.c` replaces a 12-byte zero-return placeholder. Calls at 0x1506BF44 and 0x1506C400 ignore the return value. Both callers and the ten calls to seven providers match retail.

The command holds an 11-bit sound index, a playback mode, an actor filter and a deferral flag. Indirect resources supply the actor ID through a byte lookup. The pending command clears even on filter rejection. Deferred commands increment as unsigned 32-bit values. Surface playback clamps speed to 10 or 30 and scales volume from half to full. The handler requires valid actor and resource pointers.

IDO produced 244 words and an 80-byte frame. **62 words match directly**. The 182 expected-word guards adjust register assignment and instruction order, including 31 sites with relocation changes or references. The retail code keeps the low half of the converted volume in a register across the playback split, writes the stack slot in the call delay slots and loads the sound ID on a different schedule. Moving the initial volume load to the zero-mode branch delay slot shifts most of the central block by one word. The padded result matched all 244 words, all 32 relocations and five pairs of link layouts. All 327 other object functions were preserved.

The 4,096 guest cases compared retail with unpatched IDO output. Native i386 GCC at -O0 and -O2 reproduced all 262,144 bytes of observations. Tests cover direct and indirect actor IDs, filtering, deferred wraparound, sound selection and volume scaling. They exercised 221 of 244 retail words. Two skipped loads duplicate delay-slot work. The other 21 words handle signed conversion of unsigned halfwords and exceptional float-to-unsigned conversions outside the tested volume range. Helpers were simulated. Audio output and gameplay remain unverified.

The prediction, isolated Make link and production ELF share SHA-256 `e5146d51425c15d6efacde546709f4148555c2d6e6ce0e29e7ace526737f3cd6`. Two symbol table positions moved. The other 5,947 routine slots and 189,088 protected data bytes stayed unchanged. The 763-test suite includes the new sound dispatch regression.
