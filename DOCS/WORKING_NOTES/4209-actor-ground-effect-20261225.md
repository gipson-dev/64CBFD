# Actor ground effect callback

`handleActorGroundEffect` (`func_151AB1C4`) emits all 64 words and six relocations directly in the original 64-byte frame. Keeping the captured actor live across the finalizer while limiting the probe position and hit result to an inner block restores the initial load order and the pointer spill at SP+0x28. This removes the nine guards from [Note 2054](2054-game-actor-ground-effect-callback-guarded-match-20261103.md).

## Verification

- `scripts/verify-actor-ground-effect.py` compares the raw IDO slot and bindings, linked Game text and data, registry slot 15 and the indirect call in `func_15158D2C`. Retail and linked MIPS each passed 256 cases. All reachable words executed. The original duplicate load at +0x58 is skipped.
- The installed C passed 256 native32 cases at each of -O0, -O2 and -O3. All eleven negative controls failed as expected at -O2. Query mutations exercise the difference between the actor captured on entry and the category and identity read on a hit. The helper calls are modeled. Gameplay and audio output were not tested.
- The private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit retained 132 slots. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,957 of 5,246 direct matches. Across all sections 4,556 of 5,919 (76.97%) match without word guards. The other 1,363 C functions use 93,766 guard rows.
