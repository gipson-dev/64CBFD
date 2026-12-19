# Note 3367 - Descriptor position writer

The [earlier implementation](953-game-descriptor-position-writer-and-weighted-chain-recovery-20261004.md) shared the final transform between radial and rectangular sampling. Keeping each transform in its own switch arm restores the 152-byte frame. The descriptor dimensions and rotation coefficients are captured before callbacks. The base coordinates are read after sampling. The spherical path reads the angular period after the third random draw.

## Compiler output and guarded match

IDO emits 216 words. Padding that raw output to 218 words leaves 113 positional differences, down from 196. Most follow two changes in branch delay scheduling. The 14 guards in the patch table use original compiler offsets.

- Three branch displacements account for the longer exits.
- At word pairs 105?106 and 169?170, store Z before branching and put the existing saved-RA load in each delay slot. Both branches then skip the common RA load.
- Four stack accesses move the two spherical samples down one word. Three instructions carry the period in F16 in place of F18. The low relocation for D_800A56A0 is preserved.

The resulting 872 bytes at ROM 0x171BBC through 0x171F23 match retail. The isolated build and production both reproduced the full predicted ELF SHA-256 `a7ecf44b7f9a8d2954995ca1a157c90bd2cef4eb6e92a8f5197e4f7c56e81353`. Only this slot and its symbol size changed. All 5,928 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

## Tests

The guest comparison ran 4,096 deterministic descriptors across all four modes against retail, unguarded IDO and production. It checked the three output words, callback trace, lookup angles, spherical arguments, saved registers, stack and buffer canaries. It used controlled random, lookup and spherical callbacks. Gameplay was not exercised.

Tools commit `82765d8a` checks the raw compiler shape, independently derives the retail schedule and checks the linked bytes. All 41 tests across the writer, child callback and extended child emission suites passed.

This adds one exact C function. Total is 5,324 / 5,517 (96.50%). Game is 4,651 / 4,844 (96.02%). Init and Debugger remain fully matched within their C inventories.
