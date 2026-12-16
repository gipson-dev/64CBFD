# 3128. Ground particles at `func_150E4E04`

December 16, 2026 · US Game · N492

## What the high flag controls

The [ground effect emitter](3127-game-ground-emitter-match-20261216.md) calls this routine at `0x150E477C`. It passes X and Y in the floating-point argument registers, Z and the effect ID in the remaining argument registers, then mode, triangle and slot on the stack. The [recovered function](../../conker/src/game/translation_units/111670_ground_scatter.c) processes the surface before testing whether to spawn anything. Bit 15 suppresses the burst and its follow-up. It still allows the routine to write a direction or clear a slot's status.

With a triangle, the function converts three signed vertex triples to floats and passes the nine floats by value to `func_15049350`. It negates the normal and exits for lengths below 0.0001. For a real slot and a normalized absolute Y below 0.9, it builds a basis and transforms the forward vector into the slot at offsets 16, 20 and 24. Otherwise it uses upright emission and clears byte 3 of an available slot. Slot 255 skips both writes.

## Particle submission

The routine clears one 56-byte payload, truncates the position and selects a texture. Kind 8 overrides the size range. Mode 1 attempts one allocation. Modes 0 and 2 attempt up to twelve. Mode 0 halves the initial speed and mode 2 applies a random factor, doubles the resulting speed and uses stronger vertical acceleration.

Each iteration preserves the original order of random draws, including a discarded draw between the lifetime and size calculations. Allocation failure ends the loop. Kinds 4, 5 and 9 can still submit a follow-up to `func_150E5558` when the next signed remainder modulo five is zero. It receives the last direction before horizontal scaling.

## Verification

- IDO emitted all 469 words and the 360-byte frame. Of these, 438 words match directly. The 31 checked rows reschedule the saved speed and initial load, set up the clear call, swap finite multiply operands, move the spread load past a count test and rotate three saved velocity registers. The moved branch keeps its destination. Eight rows move the two constant relocation pairs. No words were inserted or dropped.
- The padded object agreed with the original assembly for all nine functions and all 51 target relocation sites. Five placements passed ten GNU links. Each guard rejected a changed instruction and a changed relocation, for 62 rejections.
- The [particle tests](../../tools/tests/test_game_ground_particles.py) exercised 333 cases on retail and raw compiled instructions, then the same cases in 32-bit C at both `-O0` and `-O2` with undefined-behavior checks. The guest model compares every submitted byte, ordered helper arguments and external writes. Only the four unsigned conversion fallback instructions were unreachable for the halfword size input. Ten instruction mutations were rejected. The fixtures use controlled helpers and do not establish visual behavior.
- The isolated and installed runs each passed 233 tests. The audit also rechecked 11,397 unchanged shared files by hash. The private build, original assembly substitution, independent prediction and ordinary production link agreed without exclusions. All 1,454 other objects and 5,947 other named functions stayed fixed.
- The ELF stayed the same size. Its 1795 changed bytes comprise 1524 code bytes and 271 symbol and string bytes. All 189,088 protected bytes across 720 owners matched. No further compile was scheduled.
- ELF SHA-256 is `1b51f3a7223bbded58e5c6a7f697cfd402f050e15e46a4b0854cadb9aab42dc3`. Private qualification archive SHA-256 is `ac21e3a5058e9addbf6f756c60baf0a794a456eb89dd5f8d33a9958b49ea8a9d`.

## Checkpoint

The installed recount is **5,092 / 5,527 (92.13%)** overall and **4,419 / 4,854 (91.04%)** in Game. Init remains 492/492 and Debugger 181/181. There are 435 remaining differences and zero address drift. Reaching 5,251 requires 159 more matches.

Seven of nine slots in `generated_111670` now match. Next inspect the 174-word `func_150E5558` and verify the position, direction, kind and mode against its caller and the final submission to `func_15132A4C`. The follow-up remains a placeholder and receives no credit here.

The sampled PC-port drawroot output still contains empty particle and follow-up stubs. Active host build provenance remains unconfirmed. The host source, frozen Release, saves and separate tools working tree were left untouched.
