# Ground rebound callback at slot 9

The only aligned pointer to func_15139578 in the US image is at ROM 0x22E418, slot 9 in D_80089934. Neither a direct J nor a JAL targets this function. The two parents, func_15132DDC and func_15133894, pass the actor, previous coordinates, ground height and the address of the surface vertices at actor + 0x114. All 14 populated slots in this 15-entry table now resolve to converted functions.

The callback sets the contact height, reverses vertical motion and damps all six velocity components. A damped vertical speed strictly below four clears motion, friction and flag bits 0x69. Mode 2 suppresses the contact effect. Otherwise the callback snapshots the contact point, calls the float RNG once and the integer RNG twice, then submits the effect. The mutable scale constants are D_800A48F8 and D_800A48FC. Unlike slot 8, slot 9 leaves the timer alone and uses unsigned modulo 144 for a duration of 80 through 223.

The owner builds a 96-byte frame and 124 words with eight relocations. IDO emits 100 matching words directly. The other 24 guards preserve the mode comparison schedule, branch target and floating register allocation. No words are inserted or removed. Expressing the nonzero case first also removes four guards from slot 8, func_151389A8. The project now has 94,135 guards, a net increase of 20. The padder rejected stale instruction and relocation controls.

Private tests adapted the slot 8 reference and caller harnesses from Note 2943. For each callback, 582 guest cases compared retail, raw and padded MIPS, including provider mutations, signed zeros and threshold boundaries. Both complete retail parents ran 512 scenarios per callback, entering the callback 26 and 22 times respectively. Native 32-bit builds at -O0, -O2 and -O3 passed 582 cases per profile per function and caught six mutations each. These tests use modeled providers. Visible gameplay remains untested.

All 1,475 production object hashes, the ELF, map, decompressed binary and 189,088 protected bytes stayed identical. Only this routine changed language in the progress data. All 5,830 converted functions match with zero drift. Independent US ROM verification matched 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

All 541 original slots are accounted for. The 221 remaining assembly functions occupy 184,320 bytes with 82 frames for further review.
