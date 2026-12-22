# Vector dot product guard removal - 2026-12-22

func_15144A74 in game_16EE20.c computes a three-component float dot product. Grouping the X and Y products before adding the Z product preserves retail rounding. Putting the Z product first in the source expression gives IDO the original add.s operand order at +0x28.

All 13 raw words now match without relocations or CSV entries. The former guard changed 0x46048000 to 0x46102000. The complete padded owner is unchanged.

## Caller coverage

The ten direct calls are at 0x150D5D30, 0x150E6148, 0x150E6294, 0x15145484, 0x1514F690, 0x1514FC6C, 0x15151350, 0x15151714, 0x15151E14 and 0x151D9DC0. The MIPS test initialized registers and memory at each JAL and executed the original delay slot, dot product and return. Its 10,240 checks covered stack and object vector pointers, final component stores and cancellation. It compared the return bits with separately rounded binary32 operations and checked input bytes. The callers were not executed from entry.

Native 32-bit checks passed 65,536 cases each at -O0 and -O2. Three component-index mutations and a changed summation order failed at both settings. The cancellation case uses 2^26, -2^26 and 1 to distinguish the two groupings.

Production preserved all 1,475 object hashes, the linker map, ELF, four progress files and 189,088 protected bytes. All 5,688 converted functions still match with zero drift. Of these, 3,983 have no CSV entry and 1,705 have at least one. The 92,906 rows include relocation bindings. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. This removes a guard without changing conversion totals.
