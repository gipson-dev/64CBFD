# Init sequence replacement stack accesses

[Note 632](632-init-sequence-buffer-replacement-match-20261001.md) recorded the original five guards for `func_10008CE8` (`replacePlayerSequence`). Keeping the current sequence ID slot as a u16 pointer gives IDO the retail save and reload at sp+0x2C. The buffer release now passes a void pointer through the 32-bit address type, avoiding the implicit integer conversion warning while preserving the register schedule. The caller at 0x1000D440 passes a player index and a sequence ID and checks for -1.

The raw object matches 123 of 126 words and all 26 relocations. The remaining three guards at 0x040, 0x0F4 and 0x198 move one player offset spill and its reloads from sp+0x28 to sp+0x34. Explicit offset variants enlarged the 64-byte frame. This remains a guarded match.

Run `python3 -B scripts/verify-init-sequence.py`. The fresh raw and retail loops passed 192 paired MIPS cases for three players, allocation failure, buffer reuse, replacement, size alignment and busy state. Six SDK32 cases at each of -O0, -O2 and -O3 exercised the two-million and four-million polling limits. A wrong retry comparison and a missing length alignment failed at every level. Audio and memory services are modeled. Playback was not tested.

All 26 neighbors and the entire fitted object were unchanged. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Duplicate recipe warnings and the separate func_10018790 call warnings remain. All 5,919 linked C functions match without drift and 132 assembly slots remain. Independent verification matched the complete 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
