# Actor frame interface - 2026-12-22

## Callers and contract

The dispatcher func_150636F0 already passes pointers. The definition of func_150FFCC8 and its other caller func_150FF840 now agree on the actor, position, direction, up and right pointer types. Only the actor passed from the byte-oriented caller needs a cast. The helper passes the frame outputs, a signed global and an unsigned byte to func_151D5A18. It then passes the same position twice to func_151D3E6C with command 0x8003A and returns the result.

## Verification against c8c85aad

All 25 raw words match after six relocations, without guards. With both callees controlled, 1,024 MIPS cases covered four global values and every byte value. The native 32-bit harness passed 131,072 calls across two optimization levels and rejected ten mutations. The dispatcher, launch and steering regressions passed. These tests check the call contract and leave the two assembly callees in place.

Make preserved all 1,475 object hashes, the ELF, map, progress files, patch CSV and 189,088 protected bytes. The linked count remains 5,584/5,584 with zero address drift. The independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No port changes or additional matching credit.

## Next conversion

The private midpoint candidate for func_151D3E6C emitted 41 of the required 42 instructions. Compare the branch-likely delay slot, the actor slot division by 0x32C and the timing of the third floating argument transfer. Check the two other callers func_150FDF38 and func_150FE49C before adoption.
