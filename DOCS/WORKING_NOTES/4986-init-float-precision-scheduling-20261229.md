# Init float precision scheduling

[formatInitFloatingPoint](../../conker/src/init_1420.c#L54)
(`func_10001550`) still assigns precision six for a negative request
and precision one for zero with g or G. Making the sign comparison
explicit lets IDO match 193 of 296 words directly. The 216-byte frame
and all 14 raw relocation sites are unchanged from the previous compile.
Separating the ldiv result declaration and assignment removed IDO warning 851 without changing generated code. See [Note 661](661-init-sdk-float-formatter-match-20261001.md) for the
original recovery.

## Verification

Run `python3 scripts/verify-init-float-formatter.py` with a US build
under WSL. It checks the call at 0x10002BF0, all 103 remaining guards,
the relocation bindings and the complete linked slot.

- The raw IDO and retail guest streams each passed 2,040 cases using
  the original classifier, division, copy and layout routines. The
  comparison covers the 52-byte descriptor and 64 output bytes.
- Native O0, O2 and O3 matched the same vectors with a little-endian
  classifier adapter and a native layout wrapper. Cases cover f, e, E,
  g and G with signed zero, rounding boundaries, infinities and NaN.
  No hardware floating-point exception behavior is claimed.
- The private padded object including six neighbors and independent
  ELF matched the baseline. Production preserved 1,475 object hashes,
  ELF, map, binary and progress.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,888 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
