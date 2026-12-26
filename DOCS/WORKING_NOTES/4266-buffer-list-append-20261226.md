# Buffer list append

## Game

`func_15188A58` (`appendBufferNode`) now emits all 17 words directly. The helper clears the incoming next link, walks the nonempty list to its tail, and updates the head only for an empty list. Expressing the nonempty case first and assigning the next node inside the loop condition restores the branch layout and register lifetimes. All 13 guards are removed.

The two linked calls at 0x15188930 and 0x15188A3C pass the addresses of the owner and keyed list heads. Both callers now use a typed pointer-to-pointer parameter without a cast. The declaration change is local to the list implementation. The separate startup code still clears both adjacent words through its existing array view.

## Verification

- `scripts/verify-buffer-list-append.py` compares the unpadded IDO output against the production slot and the full linked Game code against retail. It runs 64 direct MIPS cases and 64 more through the two registration functions. Allocation, count lookup and buffer clearing are controlled services. The tests check the two heads and a 1,024-byte node region for each case, including the byte retained at offset five.
- The script checks lists of length zero through 31. Native SDK32 tests passed 32 cases each at -O0, -O2 and -O3. These cases cover appending a fresh node to acyclic lists. They do not cover allocation failures.
- All 14 neighboring compact functions, including both callers, retained their code and relative relocations. Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. Assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,283 guarded functions use 92,683 rows.
