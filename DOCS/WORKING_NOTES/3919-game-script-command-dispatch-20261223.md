# Script command dispatch and caller guard removal

Recovered func_1509BFB0 in game_C8950.c. The aligned Game scan found 71 direct calls from 21 C functions across 18 source files. No aligned literal pointer was found in the decompressed image. The wrapper func_1508EB90 forwards the provider result. The shared header and 12 local declarations now agree on the signed word result and a single named argument before the variable list.

## Packet and return convention

The first two variable arguments carry the packed provider and selector, then the command key. The high nibble of the low halfword selects the one-based provider in D_800884D4. The low 12 bits and key become the first two words in D_800D2F60. The named count describes the extra words only. The dispatcher sets D_800D3840 to count plus two, calls the provider, restores the prior count and forwards the result. The packet contents stay shared. Retail assumes valid inputs and does not check for a null table entry.

## Matching and verification

The raw IDO function has 93 words and a 48-byte frame. Sixteen guarded rows reconcile scheduling, the key's stack slot and packet relocations, omitting one duplicate high relocation for the 92-word slot. The corrected return type also lets IDO reproduce all 180 instructions of func_150E0D90 and all 337 instructions of func_150C7E00 directly. The latter retains three alignment words. Removing 16 and six obsolete guards respectively brings the project to 95,476 guards, down six overall.

Private tests under conker/build/asm-3919-private compared 672 cases on retail, raw and padded MIPS. They exercised all 14 populated provider slots, counts zero through ten and 56 calls through the actual func_1508EB90 wrapper. Modeled providers checked packet state and changed the count before returning a distinctive value. Native 32-bit tests reproduced all 53,760 trace bytes at -O0 and -O2 and detected changes to the selector mask and packet count. These tests cover dispatch and do not verify individual provider behavior or gameplay.

Production used 19 compiler invocations across 18 source files including both generated_B3020 profiles. All 1,475 objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,864 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 assembly slots, 187 remain totaling 144,376 bytes with 50 frames for review.
