# Three motion callbacks now match directly - 2026-12-24

The dispatcher in `func_151321D0` uses the following entries of `D_800898B0`. Each callback now emits all 53 instructions directly from C. Each previously needed 33 word guards.

| Slot | Callback | Source |
| --- | --- | --- |
| 2 | func_150CBE88 | generated_F8590.c |
| 4 | func_150CB008 | generated_F5800.c |
| 7 | func_150CA07C | generated_F5800.c |

Keep the `s32 (u8 *)` interface. A typed local changed IDO register allocation. Expanding the typed field accesses at each use instead preserves the original schedule. The common prefix in `include/game/effect_motion.h` covers the angles, position, velocity, spin and gravity. Pass a stable pointer because the macro evaluates it repeatedly. The frame interval can overlap the record, so reloading it after stores matters. Both objects depend on the header.

## Verification

Run `python3 -B scripts/verify-motion-callbacks.py` in the US build environment. It checks fresh IDO output against the US image, both frame interval relocations per body and the absence of guards.

- Each callback passed 1,296 guest cases and 96 cases through the 13-word dispatch window, including the zero-index skip. The earlier dispatch gates are outside this window.
- Each of -O0, -O2 and -O3 passed 1,944 native cases with 32-bit UBSan. Tests include subnormals, infinities, signed zero, NaNs and eight overlapping interval locations. Native NaN results may differ in payload on written fields. No gameplay test was performed.
- The private comparison found exactly the 99 expected word changes before padding. The complete production objects matched with the guards removed, including the alignment word following func_150CB008.
- Production Make recompiled both owners. All 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes stayed identical. The follow-up dry run was current.
- The original 541-slot inventory still has 136 assembly slots. All 5,915 linked C functions match. The 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,760 word guards across 1,796 functions and 4,119 guard-free functions. No conversion credit changed.
