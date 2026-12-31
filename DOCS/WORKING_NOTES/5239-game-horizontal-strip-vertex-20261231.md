# Horizontal strip vertex stores - 2026-12-31

[drawHorizontalAttachmentStrip](../../conker/src/game/generated_1CA420.c#L400)
(func_1519D9F4) interleaves the X and Z coordinates of the second vertex
with its color and texture writes. IDO matches 368 of 512 words directly,
up from 361. Words 292, 302, 306, 307, 308, 310 and 312 now match without
guards. No new sites were added. The remaining 144 rows modify words.

## Verification

- The 200-byte frame, 19 relocations, 22 neighboring functions and
  data sections stayed intact. The fitted object matches the baseline.
- The [horizontal strip study](../../tools/tests/test_game_horizontal_strip_1519d9f4_study.py)
  originally rejected the changed order. It now checks the exact order
  of nine stores separately in each stream. It verifies each address
  and width, a stable cursor and no intervening external reads. It
  compares values by field within that group alone. The flag store
  and other events remain ordered. This assumes a writable vertex
  allocation separate from the stack. Fault order is outside this check.
- All nine store-offset mutations and two additional value mutations
  were rejected. Guest replay checked 288 cases including vertex bytes.
  The attachment producer check covered 16 paired cases. Helpers are
  modeled. No gameplay or hardware test ran.
- Production Make preserved all 1,475 object hashes, ELF, map, binary
  and progress CSV. All 5,919 converted functions match without drift.
  Native names, guard counts, Debugger floating-point and assembly
  retention checks passed.
- scripts/verify-us-rom.py verified 67,108,864 bytes with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game has 4,503 guard-free functions and 743 guarded functions,
with 58,919 modifying guards and 2,673 checks. The project has 5,129
guard-free functions and 790 guarded functions, with 65,563 modifying
guards and 2,704 checks. No assembly classification changed.
