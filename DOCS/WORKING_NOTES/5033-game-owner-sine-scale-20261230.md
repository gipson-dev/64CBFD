# Game owner sine scale

[updateOwnerSineScale](../../conker/src/game/generated_1E34C0.c#L109)
now emits all 48 instructions directly. An explicit jump to the update
call keeps both scale stores ahead of the call. IDO eliminates the jump
and emits the final store at +0xA4, the call at +0xA8 and a NOP at +0xAC.
This removes both remaining guards from [Note 4630](4630-game-owner-sine-scale-period-20261228.md).
The 40-byte frame, ten bindings and three alignment words are unchanged.

## Verification

[The replay script](../../scripts/verify-owner-sine-scale.py) checks that
the guard list is empty and compares raw IDO code and bindings to the
fitted object. Both resolve to the retail instructions. The literal pool
check requires the new 192-byte extent. The neighboring constructor
retains its code and relocations.

All 48 instructions ran across 1,584 guest cases. The callback dispatcher
passed 32 cases, the connected helpers passed 432 and 94 fault prefixes
matched. The native 32-bit harness passed 2,160 cases at each of -O0,
-O2 and -O3 with trapping UBSan and eight controls. Geometry and event
providers were modeled. No gameplay test ran.

The private object and ELF matched baseline. Focused Make preserved all
1,475 object hashes, the ELF, map, binary and progress CSV. All 5,919
converted functions matched with zero drift. The 67,108,864-byte US ROM
retained SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
