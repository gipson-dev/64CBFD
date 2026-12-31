# Game scrolling texture quad - 2026-12-31

[drawScrollingTextureQuad](../../conker/src/game/generated_FECC0.c#L31)
(func_150D1810) emits all 201 words and 28 relocation sites directly
from C. Computing the signed texture offset from scroll times 81.0f
before guMtxF2L lets IDO choose the retail display-list cursors and
floating-point registers. This removes all 43 modifying guards and
requires no scheduling label or compiler profile change.

The [verifier](../../scripts/verify-scroll-quad.py) checks the raw
object against the fitted object, binds it to the ELF and US ROM,
and checks the callback pointer at ROM offset 0x22DCA0 and twelve
trailing zero bytes. The existing scrolling quad oracle covered
every instruction in 280 guest cases across seven scene values,
four views, two buffers and five scroll values. The native case
passed at -O0, -O2 and -O3 and rejected four mutations. Rendering
helpers were modeled. Gameplay and hardware were not tested.

Production preserved all 1,475 object hashes, ELF, map, binary and
progress CSV. All 5,919 linked functions match without address drift.
The ledger contains 66,212 modifying rows and 2,704 checks. The US ROM
matched all 67,108,864 bytes and SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
