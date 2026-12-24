# Projectile smoothing matches without guards - 2026-12-24

The smoothing helper from [Note 3655](3655-game-effect-entry-smoothing-attachment-and-index-20261222.md) now precedes both projectile callers. This removes its forward declaration and gives its 0.228659f literal the first slot in the compiler's constant pool. The existing Makefile mapping to D_800AAA7C resolves the load directly. All 29 instructions match, including the 16-byte frame.

The 0.9f flyby constant from [Note 3825](3825-game-actor-flyby-20261223.md) moves to offset four in the compiler object. Its existing guard at +0x204 now expects that offset and still binds the load to D_800AAA38. No new guards were added. Comparing all 19 functions by symbol found just these two changed load offsets and identical relative relocation lists. The padded object was byte-identical.

## Verification

Run `python3 -B scripts/verify-projectile-smoothing.py` with the local US image, ELF, Unicorn and 32-bit toolchain.

- The verifier checks both float bit patterns in the compiler pool and linked Game data, the flyby guard input, and all 231 linked flyby words against retail.
- 112 vectors ran directly and through both original caller windows, for 336 guest executions. These cover nonpositive ticks, fractional tick truncation, the live global tick count, and repeated single-precision rounding.
- The same vectors passed at O0, O2 and O3 on 32-bit native builds. Changing the scale or skipping the last tick failed the checks. The fixtures cover finite coordinates and bounded tick counts. No hardware or gameplay test was run.
- Make rebuilt generated_1EF500.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,212 word guards across 1,691 functions and 4,224 guard-free functions (71.41% of 5,915).
