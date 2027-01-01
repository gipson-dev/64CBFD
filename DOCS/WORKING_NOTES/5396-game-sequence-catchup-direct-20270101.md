# Direct sequence catch-up

[catchUpActiveSequence](../../conker/src/game/generated_49D30.c#L691)
(func_1501E2F8) retains its signed deadline check, active byte checks
and restart at slot zero. Keeping the loop header on the opening line
lets the selected IDO -O2 profile interleave table addresses with saved
register stores. Moving the header back costs 13 prologue guards.

The [verifier](../../scripts/verify-sequence-catchup.py) now requires
raw equality across all 66 words and 14 relocation bindings, no ledger
entries, a 56-byte frame and the retail call site at ROM offset 0x466A0.
The ordinary compact object was unchanged. Only words 5 through 10 and
12 through 18 changed in the selected compact profile. All 55 adjacent
functions retained their bytes and bindings.

## Verification

- The guest replay covered 576 cases, 2,048 byte gates and four symbol
  rebases. Native direct and typed calls passed at -O0, -O2 and -O3.
  All 11 negative controls were detected. Helper calls were modeled.
  No live gameplay or hardware test was run.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The initial line placement screen evaluated 45,762 variants across
245 routines with usable controls. It compared instruction words as a
shortlist filter. Only this routine passed through full qualification.
Private evidence is under conker/build/asm-5402-private.
