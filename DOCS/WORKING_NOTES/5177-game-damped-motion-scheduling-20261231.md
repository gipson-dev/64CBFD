# Damped motion scheduling - 2026-12-31

[integrateDampedMotion](../../conker/src/game/generated_185560.c#L310)
(func_15158684) emits all 167 words and six relocations directly, up
from 111 direct words. The tick loop still damps horizontal velocity.
The acceleration calculations now run in X, Y, Z order, with the
factor of 0.5 applied during each position update. An IDO-only label
keeps rotation loads separate. Computing Y before Z recovered the last
two words by keeping Z acceleration in f16. The frame remains 48 bytes.

The inverse-time low relocation moved from function offset 428 to 420
(decimal). The [owner check](../../tools/check_record_display_list_renderer_151582c8_pool.py)
pins the new text and body hashes and still accepts the previous build.
Independent mutations to a neighbor, motion code, literal and relocation
were each rejected. The other 35 raw functions and literal pool were
unchanged. The complete fitted object reproduced its original hash.

## Verification

- The [motion verifier](../../scripts/verify-damped-motion.py) requires
  direct equality of raw and fitted code and bindings, zero ledger rows
  and all 167 linked words at US ROM offset 0x185B34. The suffix has
  seven public stores, 27 distinct FP expressions and no swapped operands.
- Retail and raw MIPS passed 512 motion cases and 64 dispatcher cases.
  Native SDK32 passed 512 cases at each of -O0, -O2 and -O3.
  Hardware and gameplay were not tested.
- Production preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked functions match with zero drift.
  The ledger has 66,702 modifying rows and 2,704 checks.
  The complete 67,108,864-byte US ROM matched SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
