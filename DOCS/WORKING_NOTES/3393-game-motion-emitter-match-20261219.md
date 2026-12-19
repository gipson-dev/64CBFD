# Note 3393 - Motion emitter and particle spawning

## Recovery

The callback at ROM 0x2304B0 points to `func_15189A00` in `conker/src/game/generated_1B6DB0.c`. No direct JAL was found. The constructor still produces identical code with the expanded field definitions.

A spatial check can suppress the update. When the timer becomes negative, the emitter adds 50 ticks and requires a player at squared distance strictly below 2,500,000 for that update. It emits only while the accumulator exceeds one, choosing a random point on the source segment and a randomized velocity. Successful spawns receive the stored baseline height. Failed spawns still consume one unit.

## Verification

All 303 words at ROM [0x1B6EB0, 0x1B736C) match. IDO emits 300 words. The 38 guarded changes cover register allocation, instruction order, three empty call delay slots and the resulting branch displacements. Other owner text and relocations remain unchanged.

Tools commit `fe2962b9` checks the linked slot. The linked and unguarded MIPS runs and native 32-bit GCC builds at -O0 and -O2 passed 216 cases each. The tests model helpers with fixed random and trigonometric values. Live gameplay and hardware remain untested.

The predicted ELF and isolated and production Make builds agree on SHA-256 `fb65ddb098458e2c6dd0abc771a5f638eaa06118a323415ce1d25de0db10100a`. Six symbol entries changed order. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,346 / 5,514 (96.95%). Game 4,673 / 4,841 (96.53%). All 168 remaining differences are in Game.
