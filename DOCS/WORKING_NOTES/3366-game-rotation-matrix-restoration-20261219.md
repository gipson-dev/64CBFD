# Note 3366 - Rotation matrix constructor

`func_150A7DF0` converts three angles in degrees into a 64-byte N64 matrix. It calls cosf and sinf for each angle and truncates the scaled components into split 16.16 storage. The return delay slot writes the final diagonal entry.

The [earlier C reconstruction](3334-game-radial-sprite-emitter-match-20261219.md) allocated 72 bytes. The retained routine saves RA and six single registers in a 32-byte frame. It uses two additional eight-byte pushes to hold the destination and make the trigonometric calls. The restored 150 instructions and two padding words match ROM 0xD52A0 through 0xD54FF without word guards.

The guest harness cycled through the five original JAL sites at 0x1512C970, 0x1512CB9C, 0x1512CCF4, 0x1512CF44 and 0x1512CF64 with seeded arguments and the original delay slots. It compared retail, the linked restoration and the private compiled C candidate across 4,096 angle triples. The six trig calls and their arguments, matrix bytes, output canaries, return PC, restored SP and saved floating-point registers agreed. The restored routine also passed stack-depth and lower-canary checks. The production caller `func_1512C490` still returns zero. These tests used the ROM call sites and do not establish gameplay integration.

The predicted ELF includes a symbol size change and two pairs of reordered symbol and string entries. The isolated and production builds reproduced SHA-256 `5aa64761b4a55a2b2c594177e078bf05fb07ae0ecaa0984b23ba0e6d3268e754`. All 5,928 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged.

The assembly restoration earns no C matching credit. The recount gives 5,323 / 5,517 (96.48%) overall and 4,650 / 4,844 (96.00%) in Game.
