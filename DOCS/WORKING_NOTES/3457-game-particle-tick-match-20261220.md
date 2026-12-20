# Note 3457 - Particle motion, fading and animation

## Behavior

Three retail table entries at 0x8008BD64, 0x8008C314 and 0x8008C550 reference func_151303EC. No direct JAL was found in the named routines. The callback updates lifetime and vertical speed, saves the old position, then applies motion, alpha decay and independent width and height scaling. Multiplicative scaling runs once per elapsed tick.

The animation limit is (frame count << 16) - 1. Crossing an endpoint wraps, reflects or retires the particle according to its flags. The optional update callback receives the old position. Returning zero requests disposal. Retiring particles run the optional finalizer before func_1516972C.

## Matching and checks

The 88-byte frame includes one reserved word to retain the previous position at sp+72. Both the compact compiler object and the final slot match all 428 words after resolving relocations. No word guards or compiler profile changes were added.

Controlled MIPS tests checked 4,096 cases against independently calculated motion, scale, fading, animation and callback outcomes. The 32-bit native harness passed 4,096 cases at each of -O0 and -O2. Tools commit 6692dba9 covers wrapping, reflection, expiry, callback failure and finalization order. All 71 selected tests passed. Gameplay remains untested.

Predicted, isolated Make and production ELF SHA-256 agree at `073aeb0bb0873e59c448237261415e7a8f10abde5d3607cd98abf37c6dca72f6`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. D_80089800 and D_8008A200 swapped symbol table order with their addresses preserved.
