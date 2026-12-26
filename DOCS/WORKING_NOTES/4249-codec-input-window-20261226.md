# Codec input window

The granule decoder `func_151F78B4` calls `refillCodecInputWindow` (`func_151F7F60`) and uses the returned append offset to compute the bit reservoir position. The typed view places the 8 KiB input buffer at +0x1C and the buffered byte count at +0x201C. Indexing this array recovers the callback address calculation at +0x8C and removes the [old guard](1365-codec-input-refill-guarded-match-20261014.md). The function still pads short reads relative to the window start and advances by the requested count.

## Verification

- `python3 -B scripts/verify-codec-input-window.py` selects the codec's production -g compiler recipe. All 74 words and both relocation sites match. The old and new raw -g objects differ only at +0x8C in this function. Both compiler profiles retain all 12 neighbors, symbol offsets and relocations.
- Unicorn ran 108 direct cases and 108 via the granule decoder's early exits. Tests used the linked copy and zero routines and a controlled read callback, checking the complete decoder state at and around the 0x1FFC compaction threshold.
- Native 32-bit tests passed 24,567 cases per profile at -O0, -O2 and -O3. Four controls changed the compaction threshold, bit adjustment, padding origin and stream advance. All failed as expected.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent reproduction matched the 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 4,001 of 5,246 direct matches (76.27%). Overall, 4,603 of 5,919 match directly (77.77%). The remaining 1,316 guarded functions use 93,107 rows.
