# HUD model update at 0x1509093C

The only direct call in the US image is at 0x1508F0BC (ROM 0xBC56C) in `func_1508F0A4`. The frame driver ignores the result. The draft uses a void prototype with no arguments. The adjacent renderer `func_150911F4` reads the same state at 0x800D24C8.

## What the update does

The active player's halfword at offset 0xB2 controls visibility above 90. On first use the routine loads model 185, keeps the original vertex array, copies it for the second frame buffer and stores a compact copy of the original positions and colors. Resource category 24 supplies the second shape. The current frame receives interpolated positions. Texture choices change at 480, 960 and 1200. A color ramp runs from 720 to 1200, with a separate tint for vertices 208 through 219. The vertical angle reflects at ?2. Horizontal movement begins at 1440.

## Replay evidence

Tools commit `c4b821b7` adds a US reference test and a comparison command. From the project root with Unicorn, the US image and 32-bit GCC available, run

```sh
python3 -B -m unittest tools.tests.test_game_hud_model_1509093c
d=conker/build/game-hud-model-1509093C-n2123-private
python3 -B -m tools.tests.test_game_hud_model_1509093c --source "$d/current.c" --raw "$d/current.bin"
```

The second command requires the local draft and its relocated raw bytes. The comparison covers 452 inputs, including 176 initializations, both buffer choices, the color boundaries, timer expiry, angle reflections and zero crossings. The US code, raw IDO code and native builds at -O0 and -O2 agreed on 4,887,969 trace bytes. The fixtures control asset loading, allocation, copying and randomness. They compare calls, HUD state, both buffers and the saved base shape. No live display or PC port behavior was tested.

## Remaining compiler work

The local draft is outside production. Its raw SHA-256 is `056e56e63acc578545f6ce1ed0cccf4b2390aac438d60d7e4e062e79830e3a29`. It emits 573 words in a 184-byte frame. Retail uses 558 words in a 160-byte frame. The isolated Make build preserves the payloads of 17 other functions including the caller and renderer, but the padder starts this slot with an overflow jump. A successful Make exit alone cannot qualify this function.

Start by comparing the HUD state pointer across helper calls. The draft spills the pointer and keeps a second copy in s0 for loop bounds. Retail reloads the address into t1 and saves no s0. Also compare the color multipliers. Retail computes both tints before the loop, while the draft computes the accent tint inside it. The no-unroll trial alone did not resolve the size difference. Verify the final in-slot object, full image, production build and recount before assigning credit.
