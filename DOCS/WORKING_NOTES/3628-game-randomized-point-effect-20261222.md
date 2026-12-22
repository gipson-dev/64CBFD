# Randomized point effect - 2026-12-22

Starting from 2f6d9223, converted `func_151C04F8` in `generated_1ED0F0.c` directly from assembly to C. The 43-word range starts at ROM 0x1ED9A8 and ends immediately before 0x1EDA54. All four adjacent conversions now cover 416 bytes without new guards.

## Call order and stack placement

Seven direct JAL sites pass a point, byte slot and 32-bit context. The wrapper calls func_150ADA68 first, then func_150ADA20. It submits the point to func_151541B8 with the first sample scaled by four plus fourteen, float bits 0x3F974EB9, an unsigned draw modulo 56 plus 200, zero, the original slot and context.

Declaring the sample first left two stack offsets at 0x2C instead of 0x28. Inlining both draws into the final argument list matched the object but left their evaluation order unspecified. Declaring the integer first and assigning it in a separate statement after the sample preserves the required order and reproduces the original 48-byte frame and stack slot.

## Evidence

- Big-endian MIPS32 execution checked 2,048 cases with stubbed targets, argument bit patterns, upper-byte poison, caller-saved register clobbering, stack restoration and return. The freestanding 32-bit native checks ran 4,096 cases across O0 and O2. Reversed draws, incorrect modulus and altered scale all failed at both optimization levels.
- The entire production object, linked ELF, map, Makefile, word ledger and protected data remain identical to Note 3627. Only this symbol's language changed in the Game and combined progress CSVs. No follow-up rebuild was scheduled.
- Production recount reached 5,514 / 5,514 linked matches including 4,841 Game. The [US verifier](../../scripts/verify-us-rom.py) reproduced both reference images after linking, including the 67,108,864-byte cartridge with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Next inspect func_151C0418 in the same owner. Confirm caller widths, float constants and call order independently before conversion. The remaining 537 assembly entries include 489 Game, 47 Init and one Debugger.
