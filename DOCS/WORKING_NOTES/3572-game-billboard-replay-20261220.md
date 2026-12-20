# Per-view billboard callback

## Call path and behavior

`func_1513DB00` dispatches through `D_80089E1C[actor[0x73]]` in `game_169510.c`. Entry 1 at ROM 0x22E8E0 points to `func_151408A4`. Its signature is `Vtx *func_151408A4(u8 *actor, s16 view)`. The original body occupies 0x16DD54 through 0x16E653 inclusive. All 576 assembly words agree with the US image.

The signed selector at actor+0x169 can veto the draw before screen coordinates are reset. With projection enabled the callback checks the view bounds and asks for a 64-byte vertex buffer. A fresh allocation copies the actor's template into both frames. Unless flag 4 is set, it extends the direction vector to 500 units and sets the flag. The remaining checks reject unsuitable viewing angles, a near-vertical camera vector and exhausted distance fade.

With flag 0x10 set, the projected depth and decoded sample determine whether the view's visibility byte moves toward 255 or zero. A difference of 30 still brightens the quad and 31 dims it. The four vertices face the camera, keeping their template colors and texture coordinates. The final alpha also modulates the optional attachment.

## Reproduction

Tools commit `96c778bc` adds the ROM test and comparison command. The second command requires the local ignored draft, IDO, the built project, Unicorn and 32-bit GCC.

```sh
python3 -B -m unittest tools.tests.test_game_billboard_151408a4
d=conker/build/game-actor-151408A4-n2124-private
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/d3.bin" --source "$d/d3.c" --build
```

The guest comparison checks calls, return pointer, actor, both vertex buffers and attachment across 512 inputs. The 336 successful draws and 176 rejections cover four views, both frames and fresh and reused buffers. Changing the depth cutoff to 32 fails case 13. Native GCC at -O0 and -O2 with undefined-behavior checks agreed on 97,284 trace bytes covering calls, return offsets, direction, flags, alpha, screen coordinates, visibility and both buffers. Projection and allocation are controlled fixtures. Live rendering is untested.

## Remaining compiler work

The initial 581-word draft required an overflow jump. The isolated Make check rejects it. The current `d3.c` builds to 576 words in the original 280-byte frame, with all 15 neighbors unchanged. Its slot SHA-256 is `ccffb10711e80e0c17ff1b65f1fff8d0fa1e1af06c43e8ed8dd55a3e1f7910c5`. The isolated ELF matched the candidate prediction at `bbe8bb5dc9675fdc96b9c0715c6ab87d78c9d772fbb8f02f6187e2a42b943098`. All 5,922 other linked bodies and 189,088 protected bytes stayed unchanged.

Only 22 words agree in place and 554 differ. The five direct calls appear at indices 38, 73, 81, 92 and 98 instead of 42, 80, 88, 105 and 111. Start by recovering the second signed selector load and keeping the payload pointer at actor+0x110 live across the helpers. Inspect the projection scratch offsets and the lifetime of the per-view screen-coordinate pointer before tuning the vertex stores. The production placeholder remains in place. No guards or matching credit were added.
