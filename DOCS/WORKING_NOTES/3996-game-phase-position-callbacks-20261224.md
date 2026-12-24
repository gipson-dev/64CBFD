# Two phase-driven position callbacks match directly - 2026-12-24

The callbacks from [Note 2038](2038-game-dual-phase-position-update-guarded-match-20261103.md) and [Note 2041](2041-game-embedded-dual-phase-position-update-guarded-match-20261103.md) now emit all 60 words each directly from IDO.

| Callback | Source | Phase bytes | US registration offset |
| --- | --- | --- | --- |
| func_15190F9C | generated_1BA1D0.c | 0x131, 0x132 | 0x22E7A8 |
| func_151B1828 | generated_1DD500.c | 0x120, 0x121 | 0x22E7BC |

Each routine advances the phases with signed rates, samples both angles through func_151423D8 and eases two position components halfway toward their targets. Local declaration order restores the 0x30-byte frame and first sample spill at sp+0x24. Writing each target as base plus scaled sample and updating the position with += restores the two final floating addition operand orders. This removes seven stack corrections and two operand swaps per callback.

## Verification

Run `python3 -B scripts/verify-phase-position-callbacks.py` in the US build environment. The verifier uses the historical guest oracles and native harnesses with fresh source and unpatched objects. It bypasses the old guarded snapshots.

- Each registration, both ticks relocations and both helper calls were checked against the US image. Each callback passed 2,752 guest cases covering every instruction, signed rate wrapping, callback mutations and stack alignment. The sampling helper was modeled.
- Each callback passed 6,144 native 32-bit UBSan cases at each of -O0, -O2 and -O3. Incorrect angle, easing and return variants failed for each function.
- The private comparison preserved symbols, relocations and neighboring bodies, including the alternate register profile for func_151B03B8. Both complete padded objects matched production. The four IDO pointer conversion warnings at lines 758, 763, 1799 and 1804 of generated_1BA1D0.c also reproduced on the frozen pre-change source.
- Make compiled the two owners in three compiler invocations. All 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes stayed unchanged. A follow-up dry run was current.
- All 541 inventory slots were verified, with 136 retained in assembly. All 5,915 linked C functions match. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,702 word guards across 1,789 functions and 4,126 guard-free functions.
