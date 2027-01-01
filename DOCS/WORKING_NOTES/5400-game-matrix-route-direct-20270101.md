# Direct matrix route

[transformDescriptorPointList](../../conker/src/game_16EE20.c#L2031)
(func_1514654C) delegates to func_15145EA4 when no other matrix route
applies. Writing the address as `bank - (0 - descriptor[2] * 64)`
keeps the bank in the first operand of the addition at +0x13C. The
unsigned byte promotes to signed int. Its scaled value is 0 through
16,320, so subtraction from zero stays in range and identifies the
same element within a valid bank. No pointer-to-integer cast is needed.

The [verifier](../../scripts/verify-matrix-route.py) requires exact
agreement across all 120 words, all nine bindings, the 160-byte frame
and an empty guard set. The former +0x13C substitution is gone.
Only this word changed in the raw owner. The other 83 routines and
all symbol layouts and relocation bindings were unchanged.

## Verification

- Checked all eight direct call sites, 1,728 guest cases, 864 connected
  cases using original helper instructions, 16 historical overlap cases
  and 560 further overlap cases. Lazy gates, required storage faults and
  guest-only wrapping indices also passed.
- The 32-bit native test passed 9,216 cases using the SDK converter
  and bounded callbacks for other helpers. No live gameplay was tested.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5405-private. This closes the
last guard in [Note 5352](5352-game-matrix-route-20270101.md).
