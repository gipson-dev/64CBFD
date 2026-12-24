# Identity swap handlers match directly in C - 2026-12-24

Five handlers now emit the original second comparison for command 0x2D. Four use typed event fields. The embedded pair in func_151D08F0 uses direct word reads. Each handler keeps its original release commands and compares the release identity at byte 4. Swap identity bytes are at offsets 8 and 9.

| Handler | Dispatcher | Table index | Release commands | Instructions |
| --- | --- | --- | --- | --- |
| func_150CF484 | func_15149434 | 43 | 0 | 43 |
| func_150B5840 | func_15149434 | 35 | 0 | 43 |
| func_151D08F0 | func_15149434 | 49 | 0, 24 | 46 |
| func_15198054 | func_15147D1C | 3 | 0, 2, 8 | 47 |
| func_1519986C | func_15147D1C | 14 | 0, 2, 38 | 47 |

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- The 226 relocated instructions and one alignment word after func_150B5840 match the retail image and linked ELF. Each handler has a 24-byte frame and a single helper relocation.
- Original MIPS dispatchers and tables passed 5,120 cases across all command bytes and four match combinations. The harness checks the helper target and record argument and simulates a return. Native 32-bit UBSan builds passed 15,360 cases across -O0, -O2 and -O3 with strict aliasing disabled. Gameplay was not exercised.
- The entire 1C2C60 compact text changed only at +0x98 in each of its two target functions. Both branch words changed from 0x544B0005 to 0x55620005. Function extents and relocations stayed fixed. Updated the two body hashes and complete text hash in the owner manifest. The existing literal verifier accepted the six constants and eight alignment bytes.
- All four private padded objects matched production. Make rebuilt the four affected units. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,419 word guards across 1,733 functions and 4,182 guard-free functions (70.70% of 5,915).
