# Game position billboard schedule

The position-record traversal at `func_1517BBAC` now has the native name
`buildPositionBillboards`. The call at 0x1517DF04 in `func_1517DE5C`
retains its original target. See Note 3616 for the record and callback rules.

## Reverse X scan

An explicit boolean test on the reverse X step lets IDO compare step plus
one with zero. The branch goes to the same destination as the previous
comparison against minus one. Step is always 1 or -1. The Z scan and the
bounds that protect each record load are unchanged.

At words 216 and 218 the compiler changes the comparison. From word 223
onward the remaining changes are a single rotation of t6, t7, t8 and t9.
The 163 relocation sites are identical. The 216-byte frame and 1,286-word
slot remain fixed. Direct matches rise from 293 to 409 words.

Tools commit `85a7518f` accepts both pinned IDO profiles. It maps the
new comparison and register roles back to the original schedule input,
checks that input and its relocation map, then emits guards against the
actual compiler words. This reproduced all 993 historical rows and derived
877 current rows without the ROM. Payload and relocation mutations failed.

## Verification

- Run `python3 scripts/verify-position-billboards.py` under WSL after
  building US to check the live compiler output, derived guards, caller,
  fitted object and retail slot.
- The bound raw routine passed 2,048 controlled MIPS cases and 4,096
  callback cases. Both reached all 20 call sites. The latter covered
  all four game callbacks. Native 32-bit O0 and O2 each matched 7,027,034
  bytes over 2,048 cases. These use the replay environment from Note 3616.
- The complete object including 13 neighbors and the independent
  3,208,096-byte ELF matched the baseline. Production preserved all
  1,475 object hashes, map, binary and progress.
- All 5,919 converted functions matched with zero drift. The 845 guarded
  functions use 72,469 modifying and 2,851 check-only rows. The complete
  67,108,864-byte US ROM passed SHA-1 verification against
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

This change has no new gameplay or hardware acceptance claim.
