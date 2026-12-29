# Game particle color stores

[submitRandomizedShortParticle](../../conker/src/game/generated_1CC440.c#L760) (func_151A0C0C) now seeds color2 from the style table before copying to color0 and color1. IDO stores the three identical bytes in ascending order at SP+0x74 through SP+0x76. The only changes in the compiler object text are the low bytes of these three store offsets. All 35 other functions in the primary compact object and all relocations are unchanged.

The compiler emits 140 words with a 128-byte frame. The existing split-result copy after +0x164 puts the direct stores at fitted offsets +0x1A4 through +0x1AC. Three replacements at raw offsets +0x1A0 through +0x1A8 have been retired. Of the remaining 137 rows, 106 only check existing words, 30 replace words and one inserts the copy. The function remains guarded.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-randomized-short-particle.py` in the WSL build environment. The [regression test](../../scripts/verify-randomized-short-particle.py) uses the [Note 2489](2489-game-randomized-short-packet-callback-and-byte-match-20261115.md) symbolic model on fresh IDO output. It covers all three symbolic paths, all 140 raw and 141 retail instructions, ordered floating-point operations and all 56 packet bytes, including 14 unwritten bytes. The direct replay covered all 256 mode values. Another 256 cases exercised the four retail indirect callers.

A separate native run used the current callback and adapted the historical provider mock to its current pointer return type. All 512 cases passed at each of -O0, -O2 and -O3 with strict aliasing both enabled and disabled. The harness checked the 42 defined bytes and rejected four mutations. It did not render particles or test hardware.

The private fitted object and independent ELF matched baseline byte for byte. Production retained all 1,475 object hashes, 20,292 symbols, ELF, map, binary and progress CSV. All 5,919 linked functions match without drift. The 132 retained assembly entries passed the audit. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.
