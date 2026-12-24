# Ring and impact emitters match without guards - 2026-12-24

Separate compilation units restore the retail constant pools. Naming the constants as external globals changed IDO scheduling in a private trial. Keeping the literals local preserves the instruction order.

- `func_150EFB80` in `ring_motion.c` uses -1761.0f and 0.001f at D_800A1828 and +4. All 210 words, the 240-byte frame and 17 ordered relocations match without the four former guards.
- `func_151BB61C` in `impact_spread.c` keeps 0.0200000014f (0x3CA3D70B) at D_800AA7F4. All 288 words, the 464-byte frame and 38 ordered relocations match without the two former guards. The shared declarations live in `include/game/impact.h`.
- The only neighboring instruction change before linking is the constant offset in `func_151BE210`. The pool base moved from D_800AA8A0 to D_800AA8A4 and the offset fell from four to zero. The effective address and linked code stayed identical.

## Verification

Checked callers at 0x1506A724 and 0x15149264 and ring callback slot 34. Eight regression tests passed. `python3 scripts/verify-ring-impact.py` checks compact and padded objects, ordered references, constants and impact behavior with stubbed helpers across 32 combinations in the guest and native builds at -O0, -O2 and -O3. The ring suite covers 127 native cases per optimization level.

The production build recompiled four units. The other 1,473 objects and 189,088 protected data bytes stayed unchanged. The ELF differs only in symbol and string tables. Make reported both the binary and progress file up to date on the second run.

Guard-free C reached 4,265 of 5,915 (72.10%). There are 96,985 guards across 1,650 functions and 136 assembly functions remain. All 5,915 linked C functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
