# Scaled record adjustment

The only direct call to `adjustScaledRecordValues` (`func_15034EB4`) in the retail image is at 0x150346F0. Command 0x70 in `func_150345E4` supplies the actor and indices 10 and 11. The caller skips actors without record storage. The existing byte-pointer interface stays compatible with the caller.

Reading `struct127.xz_scale` and `unk1D4` through the existing actor type restores the second floating multiply's operand order. This removes the [previous guard](375-game-record-value-adjuster-match-20260928.md) at offset 0x48. All 27 words and four relocation sites now match directly.

## Verification

- `python3 -B scripts/verify-scaled-record-adjustment.py` compares fresh compiler output to the production object and checks linked Game code and data against retail.
- Unicorn ran 315 direct cases and 210 cases through the original dispatcher. All 27 words executed. Tests compared the full actor and record buffers, including the zero-scale gate, missing storage, -1 for the second index and repeated indices that require two successive subtractions.
- Native 32-bit tests passed all 65,536 signed scale encodings at -O0, -O2 and -O3. Four mutations to the multiplier, record offset, second-index test and arithmetic failed as expected.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,999 of 5,246 direct matches (76.23%). Overall, 4,601 of 5,919 match directly (77.73%). The remaining 1,318 guarded functions use 93,109 rows.
