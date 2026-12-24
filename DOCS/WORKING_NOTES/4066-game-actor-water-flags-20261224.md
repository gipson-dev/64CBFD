# Actor water and script flags match without guards - 2026-12-24

The [actor callback](3030-game-actor-water-script-flags-match-20261214.md) compares the category with 0x34 twice. Giving that value a local before the query flags and comparing it on the left restores the retail register order at offsets +0x64 and +0x1FC. The second comparison is reachable, but the earlier branch already handled category 0x34. Its duplicate query body remains unreachable.

Only those two BNE instructions changed in the compiler output. All symbols, relocations, the 40-byte frame and three alignment words stayed intact. The padded object matched the baseline with both guards removed.

## Verification

Run `python3 -B scripts/verify-actor-water-flags.py` with the local US image, ELF, Note 3030 baseline and provider metadata, and the 32-bit toolchain.

- All 149 compiled words matched linked and retail bytes. The dispatcher, its slot 15 callback table and the variadic query helper also matched retail.
- The retail, freshly compiled and linked streams agreed on 1,612 cases each and 182 interrupted accesses. Tests reached 130 of the 149 callback words. The other 19 were verified by byte comparison.
- Native tests ran 100 vectors through direct and dispatcher calls at O0, O2 with LTO and O3 with LTO. All 600 entries passed and all 24 negative controls detected the changes. Script providers were modeled. Live gameplay and hardware were untested.
- Make compiled generated_1308E0.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,165 word guards across 1,682 functions and 4,233 guard-free functions (71.56% of 5,915).

## Other screening

For func_151732E0, 96 combinations of range temporaries, load order and comparison order failed to reproduce the complete slot. Its guard remains.
