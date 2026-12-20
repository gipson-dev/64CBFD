# Per-view billboard callback

## Call path and behavior

`func_1513DB00` dispatches through `D_80089E1C[actor[0x73]]` in `game_169510.c`. Entry 1 at ROM 0x22E8E0 points to `func_151408A4`. Its signature is `Vtx *func_151408A4(u8 *actor, s16 view)`. The original body occupies 0x16DD54 through 0x16E653 inclusive. All 576 assembly words agree with the US image.

The signed selector at actor+0x169 can veto the draw before screen coordinates are reset. With projection enabled the callback checks the view bounds and asks for a 64-byte vertex buffer. A fresh allocation copies the actor's template into both frames. Unless flag 4 is set, it extends the direction vector to 500 units and sets the flag. The remaining checks reject unsuitable viewing angles, a near-vertical camera vector and exhausted distance fade.

With flag 0x10 set, the projected depth and decoded sample determine whether the view's visibility byte moves toward 255 or zero. A difference of 30 still brightens the quad and 31 dims it. The four vertices face the camera, keeping their template colors and texture coordinates. The final alpha also modulates the optional attachment.

## Direction normalization and opacity

Resume from the ignored local `s1.c`. Caching the actor coordinates during the direction and eye subtractions keeps the origin in registers. IDO now spills Y and Z differences at sp+124 and sp+128 and branches to word 172 when the direction is already normalized. The 280-byte frame, 576-word slot and five direct call positions are intact. The raw output matches 114 words, SHA-256 `7c64e1186c6a093cfc16bb258f426922f05fff5fd2d2e61fa2cb8b317b99f691`.

The local `zTerm.py` derives 99 checked rows from the compact object's instruction fields and relocations. They adjust the opening register and stack assignments, independent instruction order, three commutative direction additions and the opacity registers and multiply order. The temporary Make build preserves all 15 neighbors. Words 0 through 171 and 541 through 575 agree with retail. In total 213 match and 363 differ. The isolated ELF matched the independent prediction at `6988908fc35fe8044b48b6f35e0da4631b3c9883b7a4d7e726e800bf5697a943`, preserving 5,922 other bodies and 189,088 protected bytes.

Tools revision `650a31fe` adds 128 normalization cases with a nonzero origin, signed directions, vertical axes and a zero vector. The tests check the 500-unit length and the positive Z fallback. Both versions passed 768 cases with 512 draws and 256 rejections. Native GCC at -O0 and -O2 matched 146,116 trace bytes. Run from the repository root with the local candidates present.

```sh
python3 -B -m unittest tools.tests.test_game_billboard_151408a4
d=conker/build/game-actor-151408A4-n2124-private
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/s1.bin" --source "$d/s1.c" --build
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/ends.bin" --source "$d/s1.c"
```

Next compare words 172 through 258. The draft moves the horizontal threshold address load to word 173 and keeps the dot product in a register. Retail spills it at sp+224 and reloads it around the clamp. A volatile weight alone moved the frame to 272 bytes and increased the length to 579 words. Keep the experiments outside production until the middle section matches.

## Earlier call alignment and boundary checks

In `k0.c`, taking the payload pointer before the optional callback and reading the signed selector twice preserve the two live pointers. Combining the camera offsets as `(view * 24 + frame) * 16` avoids carrying an extra view offset through the calls. Scalar direction and center components and shared exits keep the frame at 280 bytes and the slot at 576 words. All five direct calls align at indices 42, 80, 88, 105 and 111. The raw output matches 105 words and has SHA-256 `2d3ad18907c86e7b92a2fad86ae2be02c48ad68fdf1b97cf9c6e561cfa8026b5`.

Tools revision `a72040e3` retains the original 512-case trace hash and adds 128 inputs across all view, buffer and allocation combinations. These check the horizontal component threshold on both axes, exact distance cutoff, and zero dot product with and without flag 0x10000. Changing either axis comparison or the fade comparison to accept equality fails cases 514, 512 and 516 respectively.

```sh
python3 -B -m unittest tools.tests.test_game_billboard_151408a4
d=conker/build/game-actor-151408A4-n2124-private
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/k0.bin" --source "$d/k0.c" --build
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/prefix.bin" --source "$d/k0.c"
```

The second comparison uses a separately built private object. The local `zPrefix.py` derives 53 temporary ledger rows from the compact object's register fields, stack offsets, instruction order and relocations. It builds the owner in isolation, verifies 15 neighbors and checks the resulting slot against the derived bytes. Words 0 through 117 agree with retail. Overall 158 agree and 418 differ. Both versions passed 640 guest cases with 400 draws and 240 rejections. Native -O0 and -O2 agreed on 121,700 trace bytes. The independently predicted experimental ELF matched the isolated link at `d1160f95bd2ec7ee5af803b4598bb2661f5a210f2be5444bab63159d612e8ca5`, preserving the other 5,922 bodies and 189,088 protected bytes.

Next examine direction normalization starting at word 118. Retail keeps the three origin components live and spills the Y and Z differences to sp+124 and sp+128. The draft spills two origin components instead. The branch at 120 targets 171 rather than 172. Declaring both differences as single-element arrays alone increased the raw size to 578 words. No production source or ledger changes were made.

## Earlier reproduction

Tools commit `96c778bc` adds the ROM test and comparison command. The second command requires the local ignored draft, IDO, the built project, Unicorn and 32-bit GCC.

```sh
python3 -B -m unittest tools.tests.test_game_billboard_151408a4
d=conker/build/game-actor-151408A4-n2124-private
python3 -B -m tools.tests.test_game_billboard_151408a4 "$d/d3.bin" --source "$d/d3.c" --build
```

The guest comparison checks calls, return pointer, actor, both vertex buffers and attachment across 512 inputs. The 336 successful draws and 176 rejections cover four views, both frames and fresh and reused buffers. Changing the depth cutoff to 32 fails case 13. Native GCC at -O0 and -O2 with undefined-behavior checks agreed on 97,284 trace bytes covering calls, return offsets, direction, flags, alpha, screen coordinates, visibility and both buffers. Projection and allocation are controlled fixtures. Live rendering is untested.

## Initial compiler results

The initial 581-word draft required an overflow jump. The isolated Make check rejects it. The current `d3.c` builds to 576 words in the original 280-byte frame, with all 15 neighbors unchanged. Its slot SHA-256 is `ccffb10711e80e0c17ff1b65f1fff8d0fa1e1af06c43e8ed8dd55a3e1f7910c5`. The isolated ELF matched the candidate prediction at `bbe8bb5dc9675fdc96b9c0715c6ab87d78c9d772fbb8f02f6187e2a42b943098`. All 5,922 other linked bodies and 189,088 protected bytes stayed unchanged.

Only 22 words agree in place and 554 differ. The five direct calls appear at indices 38, 73, 81, 92 and 98 instead of 42, 80, 88, 105 and 111. Start by recovering the second signed selector load and keeping the payload pointer at actor+0x110 live across the helpers. Inspect the projection scratch offsets and the lifetime of the per-view screen-coordinate pointer before tuning the vertex stores. The production placeholder remains in place. No guards or matching credit were added.
