# Note 3354 - Matrix trail distance limiter

At 0x15018C74, func_1501878C passes list zero and ignores the result. Correcting the declaration to void left the caller object byte-identical. The limiter walks saved poses backwards from the live pose. When the first matrix's translation exceeds the distance limit, the routine applies the same scale factor to every matrix in that pose and clears the adjusted fractional halves. Zero disables the update. Missing live matrices reset the saved count.

## Match

Separating subtraction, multiplication and addition for each axis recovered the IDO loop schedule. All 291 words compile directly with an 88-byte frame and no guards. Five relocations passed seven placements and 14 neighbors remained fixed.

## Verification

Retail and candidate MIPS agreed on 2,048 cases, half through the actual caller instruction and delay slot and half directly on list one. Tests covered both banks, missing live poses, one to four matrices and distances below, at and above the limit. Native 32-bit GCC at O0 and O2 reproduced 8,396,800 bytes per run using explicit list selection for separate host globals. Tests detected an inverted factor, omitted count reset, missing fraction clear and inclusive threshold. No live gameplay test was performed.

The independent prediction changes only the target slot and its symbol size. It agrees with the isolated and production Make builds on ELF SHA-256 `46e6febccd0bf7a2d17ec597b915d92a325e3c967b570d7b5903960aff4b4106`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,316 / 5,526 (96.20%). Game 4,643 / 4,853 (95.67%).
