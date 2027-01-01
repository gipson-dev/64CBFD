# Ring effect allocation

[createRingEffect](../../conker/src/game/generated_F5800.c#L194)
(func_150C88D0) includes eight lookup bytes per entry in its allocation.
Expressing that contribution as subtraction of a negative multiple
keeps extraBytes in the first operand of the addition at +0x40. For
nonnegative counts and representable allocation sizes the multiplication
and negation are in range. The other five-band allocation term is unchanged.

The [verifier](../../scripts/verify-ring-constructor.py) checks the direct
word, all six bindings, both remaining ledger rows and the 102-word slot.
Only +0x40 changed in the raw object. All 18 neighboring routines retained
their layouts, bytes and bindings.

At +0x128 and +0x12C IDO still places the loop test before the angle-step
store and fills its delay slot with that store. Retail stores the step
first and initializes the angle in the delay slot. Reordering the header,
separating the division, changing loop forms and varying the initial
angle source did not close the gap. Do not move the division behind the
positive-count test. Zero-count behavior is observable.

## Verification

- The raw stream passed the guest cases. Four linked or normalized
  streams passed 820 cases each, with 135 fault comparisons and all
  rounding modes. Caller replay covered both sites at ROM offsets
  0xF79A0 and 0xF9A00.
- The 32-bit native suite passed 376 cases per profile at -O0, -O2
  and -O3 and rejected ten controls. Tests use bounded helper models
  and do not establish gameplay or hardware behavior.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5406-private.
