# Note 3396 - Trail sampling and expiration

## Recovery

The callback at ROM 0x2307BC processes a two-point trail created by `func_15134DAC`. The record holds the actor identity, joint index, local endpoints, previous samples and four signed callback indices. An index of -1 disables the corresponding callback. The alternate checkout retains this routine in assembly.

When the amount exceeds one, the routine transforms both local points and interpolates from the previous samples. It passes both points, scaled displacement vectors, elapsed time and the trail record to the emission callback. It carries the remaining amount and elapsed time into the next update. Invalid owners, failed callbacks and an expired lifetime can release the record.

## Verification

All 297 words at ROM [0x1622F8, 0x16279C) match in production. IDO emits 297 words from C. Fourteen guarded rows schedule the two point addresses earlier and adjust the branch displacement. Eight rows change four paired spill and reload offsets. Both Make compile recipes ran, including the companion actor point effects translation unit. Other text and relocations in the combined object were preserved.

Tools commit `89740635` tests the linked slot and retail callback table. Raw and linked MIPS builds and native 32-bit GCC at -O0 and -O2 each passed 432 cases. The MIPS checks cover callback order, interpolation, velocities, timing, rejection and expiration. External transformations and callbacks were modeled. Live gameplay and hardware remain untested.

The independently predicted, isolated and production ELF images agree on SHA-256 `3bd365cffdd8b5469d4144fed894e7a038e9665a8088d7b902aa28962531f566`. Two symbol entries changed order. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes.

Total 5,349 / 5,514 (97.01%). Game 4,676 / 4,841 (96.59%). All 165 remaining differences are in Game.
