# Note 3362 - Sky face renderer and quad batching

Slot 4 of D_800891D8 at 0x800891E8 selects `func_15111AF4` from the scene dispatcher at 0x1511027C. The renderer applies the scene yaw offset, sets up color and projection, culls sky faces, and submits the final partial vertex batch. The C source reads the packed format values from the five retail symbols at 0x800891EC through 0x800891FC.

The 651-word renderer has a 480-byte frame. IDO matches 625 words directly. The 26 expected-word guards schedule a yaw load, move a redundant command pointer copy across the color branch with corresponding distance changes, and restore initial face, axis and coordinate registers. The six switch entries resolve to words 347, 368, 385, 397, 409 and 421.

The direct call at 0x151122E8 now reaches a C implementation of `func_15110CFC`. It walks the face tiles, requests textures, expands the horizontal seams and flushes 16-vertex batches. Its 652 words include 181 direct matches and 471 differences. It earns no byte-match credit. Its 20000.0f visibility constant restores the four-byte slot at 0x800A2F20. This removes the three obsolete relocation adjustments in `func_15111858` while preserving that routine.

The guest comparison entered the retail dispatcher tail at +932 with prepared registers. All 640 cases agreed for raw renderer with retail helper and padded renderer with recovered helper. External calls used controlled providers. Native 32-bit GCC at O0 and O2 reproduced 1,518,192 bytes each over 128 direct-entry cases after pointer and endian normalization. Both detected changes to yaw, seam width, texture ID and the 300 threshold. These tests do not establish live visual behavior.

The isolated and production Make builds matched ELF SHA-256 `fa5b0a47cca92d3fee84f1f417cfdee6df1afde13318564f4cf880986f68e2c1`. The full-image prediction accounted for both code slots and sizes plus five symbol and string table permutations involving 12 symbols. All 5,946 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged.

Total 5,323 / 5,526 (96.33%). Game 4,650 / 4,853 (95.82%).
