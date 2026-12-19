# Note 3374 - Menu panel transition

The retail call at 0x151DF058 in `func_151DE8F0` passes no parameters and ignores the result. The restored void routine looks up actor 9, switches panels at zero opacity and selects animation 14 or 15. Input bits 0x10 and 0x20 are cleared during fade-out. The alternate panel gives 0x800000 priority over 0x400000 when both flags are set. The caller remains a separate recovery.

## Matching evidence

The old 12-byte placeholder occupied a 952-byte slot at ROM offset 0x20C66C. IDO emitted 238 words with 193 direct matches. The ledger moves 18 stack accesses down four bytes and changes temporary register fields in 27 instructions. Relocations and instruction count are unchanged. The tools regression test checks those constraints and compares the installed slot against retail.

The unadjusted guest code matched retail calls and observed field values across 576 cases covering both stack phases, actor presence and absence, input masks, timing, signed song IDs and both panels. A freestanding 32-bit harness passed the same cases at -O0 and -O2. Helpers were modeled at call boundaries. These checks do not establish in-game behavior.

The independent ELF prediction accounted for the slot, function size and swapped symbol and string table order of D_800AB800 and D_800996D0. Both addresses stayed fixed. The mirror and production builds matched SHA-256 `a32b7bbb2f8dad12c79331abe144d671e89888d5f37089dce1f84cde504f5244`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged.
