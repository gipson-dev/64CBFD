# Payload link handlers match directly in C - 2026-12-24

Three Game callbacks now compile directly to 43 words each. For command zero, comparing the event owner first recovers the retail temporary registers. For command 0x2D, reading the link field directly in both comparisons removes a cached pointer and restores the second branch operand order. Each function retains its 24-byte frame and one release-helper relocation.

| Function | Slot in D_8008A8D8 | Registry ROM offset | Guards removed |
| --- | --- | --- | --- |
| func_151A4D88 | 1 | 0x22F39C | 6 |
| func_1519E570 | 2 | 0x22F3A0 | 6 |
| func_151ABD54 | 9 | 0x22F3BC | 6 |

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- All 129 relocated words match the retail image and linked ELF. The three callbacks passed 3,072 cases through the original func_15149434 dispatcher, plus 9,216 native cases across three 32-bit UBSan profiles with strict aliasing disabled. These tests check the helper target and argument and simulate its return.
- The five handlers from [Note 4031](4031-game-identity-swaps-20261224.md) also passed, bringing the combined suite to 8,192 dispatcher and 24,576 native cases. No gameplay session was run.
- A separate private candidate for func_150CE694 still reverses the two loads at +0x28 and +0x2C. It remains outside production.
- All three private padded objects matched production. Make rebuilt the three affected units. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,401 word guards across 1,730 functions and 4,185 guard-free functions (70.75% of 5,915).
