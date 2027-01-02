# Recursive matrix pair resolver matches directly

Starting at fb637b74d, [resolveNodeMatrixPair](../../conker/src/game/generated_5D2C0.c#L670)
(func_15031070) now emits all 85 words and six relocation bindings
directly from C. Widening the unsigned halfword at node + 0x1E to u32
for the nonzero test preserves its value and gives IDO the retail key
register. IDO emits the argument copy at +0xC0 and adjusts the branch
offsets. Six guard rows, including one insertion, were removed. The
other 39 functions retained their raw words and bindings.

## Verification

[The resolver check](../../scripts/verify-matrix-pair.py) requires an
empty ledger for this symbol and compares the complete raw and fitted
code, relocations, linked bytes and US image. Tools commit eb2cfb09
checks the 85-word coverage separately from the historical 84-word case.

- 640 guest cases covered the four routes and bounded recursion. Raw
  and retail both skipped only duplicate words 17, 29, 64 and 71.
- 2,592 alias cases checked public access order. The real lookup ran in
  32 cases. The wrapper suite ran 648 cases including 72 recursive cases.
- The 32-bit native O2 fixture passed 2,304 cases and three early exits
  with a bounded lookup callback. No gameplay or hardware test ran.

The private fitted object, ELF and binary matched production. Targeted
Make retained all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
