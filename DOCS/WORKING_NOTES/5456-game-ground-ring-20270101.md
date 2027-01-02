# Ground ring and tile emission matches directly

Starting at e2847d047, [emitGroundRingAndTiles](../../conker/src/game/generated_F5800.c#L708)
(func_150CA150) emits 504 instructions with 35 relocation sites directly
from C. All 20 scheduling guards are gone.

The position copy precedes growth initialization. A local descriptor
pointer and an IDO label keep its address calculation after the span load.
Keeping the descriptor pointer in scope for the tile calculations displaced
four spills by one word. Scoping the tile locals separately after the
miss return restored the 360-byte frame layout and removed the unused
padding variable. The address range used by the existing checksum is unchanged.

## Verification

Run python3 -B scripts/verify-ground-ring.py in the repository WSL environment.
The [verifier](../../scripts/verify-ground-ring.py) compares a fresh raw
object with the fitted bytes and bindings, then resolves all references
against the linked ELF and checks the entire 2,016-byte retail slot at
ROM offset 0xF7600. The guest test enters from the caller at 0x15070014
and covers a null actor, a miss and a hit with tile IDs 81 through 84.

The [SDK32 fixture](../../scripts/verify-ground-ring.c) runs the actual
function body with deterministic helpers, a synthetic checksum range and
96 inputs at each of O0, O2 and O3. It checks both checksum outcomes,
ring fields, tile positions, colors, duration and tint. All 288 runs passed.
Changing the ring count, fade end or fourth tile ID triggered the expected
comparison failure in three separate controls. No gameplay or hardware test ran.

All 18 neighboring functions compiled unchanged. The private link reproduced
the ELF and binary. Targeted production Make preserved all 1,475 object
hashes, ELF, binary, map and progress CSV. All 5,919 linked routines matched.
The complete 67,108,864-byte US ROM retained SHA-1
4cbadd3c4e0729dec46af64ad018050eada4f47a.
