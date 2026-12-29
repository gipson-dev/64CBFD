# Game class-6 radius factor

[func_150A0D8C](../../conker/src/game/generated_CDE80.c#L167) scans 25 actors for each eligible class-6 record. IDO now emits the inner radius factor as 0.2f (retail 0x3E4CCCCD at D_8009F5A8). Native builds retain the mutable global and snapshot it before callbacks. This restores the opening instruction order at 0x54 through 0x60. The 173-word scan now has 27 guards, down from 31.

## Shared tables

The new constant precedes three jump tables. Both raw compiler profiles retain the same table contents and move their addends by four bytes. Updated only the expected inputs for func_150A11C4 at 0x570 and 0x5C8 and func_150A25D4 at 0x34. All three retail labels and replacements are unchanged. The Make check validates the pool extent, factor, function size and eight primary relocation sites. Private negative tests rejected changes to the factor and each relocation addend.

## Verification

- Compared retail, raw and fitted execution in 311 guest cases covering all 173 instructions. Checked 24 caller and helper cases and 692 memory fault positions. The effect provider check covers its early return.
- Ran 203 native cases each at O0, O2 and O3 and rejected eleven negative controls. The private harness used the current declarations before func_150A09D0 and the current void return for func_15035808. The historical test setup expects older definitions.
- Checked both raw profiles and all 27 fitted neighbors. All 1,475 production objects, ELF, binary, map and progress CSV are identical to the baseline.
- Verified 5,919 linked matches and the 67,108,864-byte US ROM with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger contains 73,063 modifying rows and 2,851 checks.
- Private evidence is under conker/build/asm-4928-private. This N64 change requires no host-port source changes and makes no gameplay claim.
