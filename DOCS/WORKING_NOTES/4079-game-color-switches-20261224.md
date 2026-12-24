# Base and mode color switches match without guards - 2026-12-24

In [generated_15D730.c](../../conker/src/game/generated_15D730.c), the base color writer now precedes the mode color writer in retail address order. IDO places the eight base entries at `jtbl_800A3800` and the nine mode entries at +0x20. Previously the mode entries came first and the base entries started at +0x24. Both bodies are unchanged. The relay `func_1513164C` still calls mode first and base second, which matters when output channels overlap.

## Verification

- [verify-color-switches.py](../../scripts/verify-color-switches.py) replays the IDO compile in scratch space and compares words, relocations and all 17 jump destinations with the US build. All 102 words of `func_1513137C` and 78 words of `func_15131514` were exercised in 5,888 and 2,048 guest cases respectively. Both the private prediction and production object passed.
- SDK32 native tests at -O0, -O2 and -O3 passed 5,120 direct cases per function and 2,048 relay cases per profile. The four particle draw and relocation-order tests passed. These checks do not establish gameplay or hardware behavior.
- Every neighboring compact function retained its body and relocation sequence. Make recompiled one unit. Only its object changed among 1,475 audited objects. The predicted and actual ELF matched. Relative to the baseline only symbol and string tables differed, with unchanged symbol identities. The map, extracted images, progress files and 189,088 protected Game data bytes were unchanged. A follow-up dry run was current.
- The 541-slot inventory retains 136 assembly functions. All 5,915 linked C functions matched. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,005 guards across 1,657 functions.
