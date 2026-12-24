# Six-point trail matches without guards - 2026-12-24

[func_150FF474](../../conker/src/game/six_point_trail.c) now compiles independently with its three constants at `D_800A2124`. Its six submissions share one lifetime. Each submission draws fresh dimensions, opacity and variant even after a failed allocation. The 144-word body retains its 224-byte frame and all 14 compiler relocations in order.

The [remaining burst functions](../../conker/src/game/generated_12C1E0.c) now use `D_800A217C` as their pool base. Eight compiler offsets decreased by 12 bytes, preserving the effective addresses in `func_150FF840` and `func_150FFD84`. The three explicitly named scale factors are unchanged.

## Verification

- [verify-six-point-trail.py](../../scripts/verify-six-point-trail.py) checks the compact and padded body, constants, signed carry across rebases, three retail call sites and both neighboring slots. It runs all 64 allocation outcomes for six submissions using linked MIPS code and SDK32 C at -O0, -O2 and -O3. The random and allocation helpers are controlled. No gameplay or visual acceptance is claimed.
- All nine burst and relocation regression tests passed. Tools commit `77f2b35e` checks both updated constant pools.
- Make ran two IDO compiles. The production object matched its private prediction and the other 1,474 objects stayed unchanged. Only ELF symbol and string tables differed from the prior build, with unchanged symbol identities. The map, extracted binaries, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- The 541-slot inventory retains 136 assembly functions. All 5,915 linked C functions and the complete 67,108,864-byte US ROM matched. SHA-1 was `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 96,991 guards across 1,652 functions.
