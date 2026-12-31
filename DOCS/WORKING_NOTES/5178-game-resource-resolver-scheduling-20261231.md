# Resource resolver scheduling - 2026-12-31

[resolveCachedResource](../../conker/src/game/generated_139FC0.c#L208)
is the native alias for func_1510D0EC. Its 80-byte frame, four arguments
and 31 relocation sites are preserved. An IDO-only label isolates the
odd ROM address adjustment. Adding 15 to the even transfer size once
lets allocation and DMA share the same rounding expression. Direct
output increased from 86 to 113 of 162 words. The remaining 49 guards
cover register and spill differences, including the source pointer spill
and extent publication.

## Verification

- The [resolver verifier](../../scripts/verify-resource-resolver.py) pins
  the raw code, verifies each guard and relocation, checks the linked
  slot against US ROM offset 0x13A59C and exercises all 162 raw words.
  All 13 neighboring functions and the complete fitted object matched.
- The [Note 2223](2223-game-resource-resolver-match-20261109.md) execution
  harness covered 608 cases per body, 150 retail and fitted fault pairs,
  36 rebased cases, 48 connected offset calculations and 320 caller cases
  across all 64 retail JAL windows. The native SDK32 contracts passed six
  scenarios and rejected 13 mutations at each of -O0, -O2 and -O3.
  DMA, allocation and decoding were modeled. No hardware or gameplay test.
- All 18 texture tests passed with the current ResourceCommand definition
  and direct 45-word attachment helper. The latter already matched and
  receives no new credit.
- Production preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked functions match with zero drift.
  The ledger has 66,675 modifying rows and 2,704 checks.
  The complete 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
