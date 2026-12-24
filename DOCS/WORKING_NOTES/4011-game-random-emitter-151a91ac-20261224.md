# Randomized emitter matches directly in C - 2026-12-24

In `generated_1D4E00.c`, moving the existing retained word ahead of the two saved draws restores their stack locations at SP+0x4C and SP+0x50. This removes four guards from `func_151A91AC` while preserving the order of all five random calls and the 144-byte frame.

## Verification

- Run `python3 -B -m unittest tools.tests.test_game_random_emitter_151a91ac_installed` from the repository root after linking. Tools commit `10a0aaa4` requires all 92 raw instructions and relocations to match and rejects any guard for this function.
- The private padded object matched production. Both padders preserved all 22 neighbors and passed four layouts and 12 GNU links.
- Guest checks covered 640 cases, 16 indirect caller windows in `func_151A8CEC`, five public overlaps, 64 stack overlaps and 204 access prefixes.
- Native checks covered 160 cases under six optimization and aliasing profiles. All seven negative controls fired. These checks model helpers and use finite floats. Native comparisons exclude the 12 retained descriptor bytes. No gameplay claim is made.
- Make recompiled the owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,565 word guards across 1,768 functions and 4,147 guard-free functions (70.11% of 5,915).
