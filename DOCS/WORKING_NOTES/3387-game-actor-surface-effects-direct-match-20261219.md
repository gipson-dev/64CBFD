# Note 3387 - Actor surface effects

## Recovery

Replaced the placeholder in `conker/src/game_161520.c`. Both retail calls in `func_1505A9AC` pass channel 255 and context 1. That caller remains a separate production stub. The recovered routine rejects null actors, type 99 and failed position checks. It samples the floor, submits a burst and selects extra effects by descriptor category and surface flags. Native code draws random values in explicit sequence to preserve IDO evaluation order.

## Verification

All 266 instructions at ROM [0x164CEC, 0x165114) match without new guards. The custom Make recipe compiled the owner and its separate actor point effects source. The combined object preserved neighboring code and relocations. Isolated and production builds reproduced predicted ELF `96882d3bbdf80b5c26e249e0fde0f9c899a0df99251545dea1b22a2442706551`. Nine symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Tools commit `652115f3` checks the slot, constants, retail call sites, helper arguments and both indirect factories. All 864 cases passed in the guest and native 32-bit builds at -O0 and -O2. Guest coverage reached 264 instructions. The two remaining divide-by-zero traps guard division by 101. External helpers were modeled. Gameplay and hardware remain untested.

Total 5,341 / 5,515 (96.84%). Game 4,668 / 4,842 (96.41%). All 174 remaining differences are in Game.
