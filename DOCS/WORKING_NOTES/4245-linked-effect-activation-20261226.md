# Linked effect activation

The initializer `func_15010680` installs `activateLinkedEffect` (`func_150EA904`) in `D_800E0940`. At expiry, `func_151C455C` passes the position pointer and the linked record index. The callback ignores the position. Its definition, public prototype and callback slot now agree with that pointer and signed index interface.

Indexing a typed 160-byte record restores the base and offset register order. Replacing the low two flag bits with 3 for kind 0xE0 preserves the upper six bits and restores the final register sequence. All 16 words and both relocations match directly, removing the [eight prior guards](054-game-indexed-record-flag-match-20260925.md).

## Verification

- `python3 -B scripts/verify-linked-effect-activation.py` checks fresh compiler output and the complete linked Game text against retail. Unicorn exercised 960 expiry cases including 60 indirect calls and reached all 16 callback instructions. The tests check position and index arguments, timer, return status and the entire eight-record buffer.
- Native 32-bit tests used the registration function with the corrected header declarations. All 65,536 kind and flag combinations passed at each of -O0, -O2 and -O3. Four changes to the tag, mask, setting and stride failed as expected.
- The focused Make rebuild covered the installer, startup reset, expiry caller and callback. No additional matching credit was assigned to callers.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,996 of 5,246 direct matches (76.17%). Overall, 4,598 of 5,919 match directly (77.68%). The remaining 1,321 guarded functions use 93,112 rows.
