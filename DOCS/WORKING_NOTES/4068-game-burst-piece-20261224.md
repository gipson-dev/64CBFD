# Burst piece factory matches without guards - 2026-12-24

The [factory](2435-game-burst-piece-factory-guarded-match-20261114.md) now takes Z as a signed halfword, like X and Y. Its [caller](2434-game-randomized-burst-direct-match-20261114.md) explicitly narrows the unsigned sum after applying the random offset. This preserves wrapping even at the signed word boundaries.

The sole change in compiler text was the fifth argument load at +0xE8. IDO now emits the retail signed halfword load at stack offset 0x72 in place of the word load at 0x70. The 96-byte frame, caller instructions, symbols and relocations are unchanged. Removing the guard preserved the padded object.

## Verification

Run `python3 -B scripts/verify-burst-piece.py` with the local US image, ELF and SDK32 toolchain. The script adapts the historical test harness to the signed argument and current record field name in a temporary directory.

- The factory and caller matched all 130 and 87 words respectively. The aligned image scan found one direct call at ROM 0x1A7FE4 and no pointer literals.
- Guest tests ran 880 factory cases, 52 interrupted accesses and 108 connected caller cases. They reached 127 factory words. The remaining three were verified by byte comparison.
- Native tests checked all 184 record bytes for 304 cases at each of O0, O2 and O3 with UBSan. All six controls were detected at each level. Four additional wrap cases passed with both functions connected in the guest and each native build. Allocation, floor queries and random draws were modeled. Gameplay and hardware were untested.
- Make compiled generated_1A7260.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,163 word guards across 1,680 functions and 4,235 guard-free functions (71.60% of 5,915).

## Other screening

For func_150EF910, 48 variants of the alternate endpoint comparison failed to reproduce the complete slot. Its guard remains.
