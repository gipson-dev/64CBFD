# Record parameter updater matches without guards - 2026-12-24

[Note 2174](2174-game-record-parameter-updater-match-20261107.md) recovered both optional stores and the final clear. Giving the value and kind stores separate braced blocks lets IDO emit the address setup at +0x2C before the subtraction at +0x30. The LO16 relocation for D_800D3098 now lands at +0x2C directly. All 34 words of `func_150A2940` match without a frame or guards.

## Verification

Run `python3 -B scripts/verify-record-parameter.py` with the local ROM, ELF and 32-bit toolchain. The relocated compiler output matched the linked and retail slots.

- The guest model reached all 34 words across 244 cases, including full-width sentinels and pointer reloads after aliasing stores. Tests also covered 23 interrupted accesses and five cases through the original six-word caller window.
- Native checks passed 225 cases each at O0, O2 and O3 and detected seven faulty variants. These use valid record arrays. The caller window does not cover the complete dispatch switch or gameplay.
- Make compiled generated_CDE80.c with both the normal and paired profiles. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,215 word guards across 1,693 functions and 4,222 guard-free functions (71.38% of 5,915).
