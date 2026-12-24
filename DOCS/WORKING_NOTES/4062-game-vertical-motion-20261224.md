# Vertical motion matches without guards - 2026-12-24

The [vertical motion function](2844-game-vertical-motion-match-20261203.md) now precedes the [boundary check](3897-game-actor-boundary-20261223.md). Its two 0.05f literals occupy offsets zero and four again. The existing D_800994E0 mapping resolves both loads directly at +0x74 and +0xC8. All 143 words match without a stack frame.

The boundary bias moved to offset eight in the compiler pool. Its existing guard at +0x124 now expects that offset and still binds to D_8009943C. Comparing 89 functions by symbol found only these three load offsets changed. Relative relocations, the rest of the constant pool and the padded object stayed identical.

## Verification

Run `python3 -B scripts/verify-vertical-motion.py` with the local US image, ELF, Unicorn and 32-bit toolchain.

- The script checks all three compiler constants against linked data and compares the linked motion and boundary routines to retail.
- 504 finite cases ran directly and through all seven original call sites for 4,032 guest executions. The checks compare all 812 actor bytes against a single-precision model and verify the linked actor store in the delay slot at 0x150B18BC.
- Native checks passed 504 cases each at O0, O2 and O3. Changing the step size, terminal speed, loop bound or fallback factor failed the checks. These cases cover bounded frame times and the retail 0.1f step. No gameplay or hardware test was run.
- Make rebuilt game_83300.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,203 word guards across 1,687 functions and 4,228 guard-free functions (71.48% of 5,915).
