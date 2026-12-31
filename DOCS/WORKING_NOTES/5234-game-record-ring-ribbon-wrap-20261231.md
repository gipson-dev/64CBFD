# Record ring ribbon wrap check - 2026-12-31

The [record ring ribbon renderer](../../conker/src/game/generated_204660.c#L554)
(func_151D80C4) explicitly tests the boolean result of the signed
index comparison when stepping backward. Negative indices still wrap
to the final record. IDO changes 16 temporary register assignments
and now emits the instructions at +0x604 and +0x610 directly. The direct
count rises from 220 to 222 of 405 words, leaving 183 guards.

## Verification

- Both compiler profiles preserved neighboring function payloads and
  data sections. The fitted object matched the prior object exactly.
- The [record ring verifier](../../scripts/verify-record-ring-ribbon.py)
  checks fresh IDO output, all 16 relocations, the ledger and linked
  retail bytes. The live-value proof checked 404 words, 560 obligations
  and six calls. The unreachable word at +0x1A8 matches separately.
  No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,945 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,589 modifying
guards and 2,704 checks. No assembly classification changed.
