# Note 3443 - Joint surface effect

## Behavior and caller

The three wrappers func_1506FF78, func_1506FFAC and func_1506FFE0 select presets 0, 1 and 2 with group 1 and alpha 255. They now have an explicit declaration in game_981E0.c. Their object remains identical. The caller supplies a valid index into the 44-byte records at D_800A0640.

The callback transforms a joint offset, probes for a surface and samples the color. It submits a flash, copies the motion record on successful allocation and emits two particles and a ring even if allocation fails. The first particle always lasts 41 ticks but consumes a random draw. The alternate CBFD-Recompiled source helped identify this flow. Retail reads the joint as a byte, delay and yaw as signed halfwords, and the scale and rate fields as floats. The implementation uses the surface and color layouts from func_150CB1F4.

## Match and validation

The complete generated_F9430.c object emits a 384-byte frame and 376 of 430 words directly. The other 54 words are permutations within four regions covering probe setup, height and color arguments, floating-point control and color stores, and ring initialization. Each region preserves its instruction multiset. The guards include the relocated D_800A06C8 load. The final 1,720 bytes at ROM 0xF9430 through 0xF9AE7 match. The five other functions kept their code and relocations.

Retail, unguarded and guarded MIPS agreed across 1,024 inputs with the linked presets and simulated helpers. A 32-bit native harness checked 1,024 inputs at each of -O0 and -O2 with modeled presets. Tools commit c72bb0ca exercises the linked callers across missing actor, missing transform, probe miss, allocation failure and success. All 57 tests passed. Rendering and gameplay remain untested.

The independent comparison accounted for six reordered symbol records. Predicted, isolated Make and production ELF SHA-256 is `7074211531d953bf9bc8dd9f74a5f96047f7cd042b7734e9c26e44a1dfedaecb`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were unchanged.

Total 5,395 / 5,513 (97.86%). Game 4,722 / 4,840 (97.56%). All 118 remaining differences are in Game.
