# Effect trail drawing

The callback entry at 0x8008A2B4 (ROM 0x22ED74 in 22ECC0.rodata.s) points to `func_150DD640`. No direct J or JAL was found. The renderer walks the ring of points populated by `func_150DCEA0` in reverse. It offsets each vertex pair using the camera and trail width. At a texture wrap it duplicates the seam and subtracts 16,384 from the texture coordinate of the preceding pair.

## Retail alpha and native behavior

With actor flag 2 set, the first pair starts at the actor. The instruction at 0x150DD83C loads the point index from sp+152 without a preceding store on that path. The retail build preserves that load. The GNU C branch explicitly selects the newest point for alpha. The native result can differ from retail when the stack contains another index. The tests only seed valid indices. They do not establish the value left by a live caller.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_trail_draw_150dd640` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. IDO emits all 548 words with the retail 192-byte frame and all seven calls in place. 256 words match directly. The independent schedule rotates five temporary registers after material setup, exchanges two independent instructions and moves the point spill and reload from sp+108 to sp+112. The 292 guarded changes yield all 2,192 retail bytes.

Retail and raw guest traces agreed for two sets of 256 inputs with different initial stack values. Each produced 189 draws. Changing the index changed only the first pair's alpha in 90 cases. With the newest point selected, both native optimization levels agreed on 55,544 bytes of vertices and commands. The harness checks helper arguments with controlled returns and catches mutations to seam wrapping, axis choice and alpha selection. Live rendering remains untested.

The predicted, isolated Make and production ELF agree at SHA-256 `9eba035bba827a2915da45116753426a166dde25f3c0e74124054589fe578b78`. All 11 neighboring functions, 5,922 other linked bodies, 1,454 other objects and 189,088 protected bytes stayed unchanged. No symbol metadata moved.
