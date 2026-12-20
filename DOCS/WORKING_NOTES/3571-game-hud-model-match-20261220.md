# HUD model updater

The frame driver `func_1508F0A4` calls `func_1509093C` without arguments and ignores its result. The restored void function selects the frame buffer, initializes the two shapes, interpolates positions, assigns paired textures and tints and updates the display angles. See [Note 3570](3570-game-hud-model-replay-20261220.md) for the earlier private experiments. Its draft instructions are historical.

## Compiler and guard audit

IDO emits 560 words in a 160-byte frame. 182 words agree in place before scheduling. Using a halfword temporary for paired texture assignments recovers the original load sequence. A one-element array for the clamped weight keeps the three accent calculations outside the loop, leaving the scaled numerator in ra for later comparisons.

The 134 checked rows include nine HUD state address pairs, register allocation, independent instruction scheduling and one floating multiply operand exchange. The base pointer stays in v0, so the high half of D_800D2558 moves to the branch delay slot and the extra copy disappears. The two branches crossing removed instructions have corrected offsets. The store at raw word 375 writes the local tint to sp+76. No load reads that slot and the address does not escape. Removing this spill and folding the copy reduces the routine to 558 words. The final 2,232 bytes match the US image at ROM 0xBDDEC, SHA-256 `1e39bb023277e8f3642b5df661f8d9bc420aef8a20e78dbcddd3be95654b4206`.

## Reproduction and scope

Run `python3 -B -m unittest tools.tests.test_game_hud_model_1509093c` with the US inputs, existing ELF, IDO, Unicorn and 32-bit GCC. Tools revision `72393349` rebuilds the owner, checks all 17 neighboring payloads and relocations, recompiles the unpatched primary recipe and compares guest and native results. The no-unroll override remains specific to func_1508F9F4. All 452 cases agreed across 4,887,969 trace bytes at both native optimization levels. This exercise uses controlled helpers and does not verify live rendering.

The predicted, isolated Make and production ELF agree at SHA-256 `4a52d18f2320f18e36e3c5c9e799968e707f63ab9887bd24359f67bf3027fd57`. The link preserved 5,922 other function bodies, 1,454 other objects and 189,088 protected bytes. Thirteen symbol metadata positions moved. The production recount reports 5,461 / 5,511 with zero address drift. Next inspect `func_151408A4` (576 words, 541 differences).
