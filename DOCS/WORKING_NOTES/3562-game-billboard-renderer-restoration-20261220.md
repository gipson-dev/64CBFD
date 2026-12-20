# Billboard renderer restoration

Descriptor 14 selects `func_150A6860` at 0x8008B788 (US image offset 0x230248). The list renderer in `func_151674F8` calls the draw slot with the output cursor, node and view. The callback builds four vertices, updates cached texture and render state and submits two triangles.

The original `conker/asm/D3D10.s` keeps four XYZ triples in f0 through f11, saves f20 through f23 individually and uses 64-bit shifts and stores through the uncached alias. These register choices indicate handwritten code. The branches at 0x150A6A5C, 0x150A6E3C and 0x150A6F2C share the same 80-byte frame. The Makefile keeps their addresses as zero-size labels. The four placeholder bodies represented one counted C slot. This restoration adds zero C matches and zero word patches.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_billboard_match` with Unicorn, the local US image and production ELF. The descriptor, caller bytes, all 462 instructions and both padding words match retail. Across 768 MIPS64 cases the test reached every instruction and checked packed vertices, texture reuse, display-list commands, state and return cursor. Texture and trigonometric helpers are stand-ins. The default combiner can be reissued because the 64-bit comparison includes the upper bits of a packed vertex. Hardware rendering and the separate PC port remain untested.

Independent prediction, isolated Make and production agree at ELF SHA-256 `9d514b7e8d78c4c1014e4bc3637b747c6c12ae73ee0043ac5dfdb20213a2e48c`. The comparison preserved 5,922 other named function bodies, 1,454 other objects and 189,088 protected bytes. Production recount found 58 differing C functions and no address drift.
