# Linked key event callback

`handleLinkedKeyEvent` (`func_15133588`) emits 72 words and three relocations directly in the original 48-byte frame. Indexed reads of the two event keys in command `0x2D` let IDO schedule the flags load in the branch delay slot. This removes all five guards from [Note 2141](2141-game-linked-event-callback-match-20261106.md), including the extra instruction they previously supplied.

## Verification

- `scripts/verify-linked-key-event.py` compares retail, linked and independently compiled code. Each passed 8,128 event cases, 1,152 alias cases, 288 connected helper cases and 90 cases through three dispatch windows for classes 25 and 72. The raw code now agrees with retail at all 62 tested access cuts, including the fault PC and delay slot. Word 33 is unreachable in the original control flow.
- The installed C passed 4,240 SDK32 cases and rejected nine negative controls at each of -O0, -O2 and -O3. The native fixtures use repeated bytes in the second key to avoid host byte-order ambiguity. Guest tests cover big-endian aliases. Callback services are modeled and gameplay was not tested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,956 of 5,246 direct matches. Across all sections 4,555 of 5,919 (76.96%) match without word guards. The other 1,364 C functions use 93,775 guard rows.
