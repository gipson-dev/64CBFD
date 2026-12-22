# View effect owner - 2026-12-22

## Call contract

The only direct call to func_151CCE94 is at 0x151C9CA4 in func_151C9BA0, on the command 12 and 22 path after func_151CAD28. The extracted image contains no absolute pointers to the helper. Its argument is the caller's struct108 owner.

When D_800BE616 is zero the helper makes no call. Otherwise it requests the green type 0x5A effect through func_151A4FD0 using the unsigned view byte at owner offset 0x23D, callback 1 and four extra bytes. On success it copies the guest pointer to the extra storage at record offset 0x20. The copy uses the address of a local pointer. Declaring the record before that pointer restores the retail stack offset of 0x28.

## Verification against 86c3f47b

All 29 instructions match directly from C with four relocations and no guards. The controlled allocator and copy tests covered all 256 view values, three enable values and both allocation outcomes in 1,536 MIPS cases. The native 32-bit tests covered all enable and view bytes and both outcomes at two optimization levels, passing 262,144 calls and rejecting 12 mutations.

Make preserved all 1,475 production object hashes, linker map, ELF, patch CSV and 189,088 protected bytes. Only the helper's language tag changed in aggregate and Game progress. The earlier cleanup, bone, effect and actor regressions passed. The linked recount reached 5,595/5,595 exact with zero drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host build or visual acceptance claim.
