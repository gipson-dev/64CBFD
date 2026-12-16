# 3129. Ground follow-up at `func_150E5558`

December 16, 2026 · US Game · N493

## Call and orientation

The [ground burst](3128-game-ground-particles-match-20261216.md) calls [this function](../../conker/src/game/translation_units/111670_ground_scatter.c) at `0x150E5520`. It passes X and Y in the first two floating-point argument registers, Z and direction X in the last two integer argument registers, then direction Y, direction Z, kind and mode on the stack. The direction comes from the final attempted particle. The callee leaves mode unused.

The function clears a 124-byte sprite descriptor. Rotation Y comes from `func_150484A0(dx, dz)` and rotation Z from `func_150484A0(dx, dy)`, each multiplied by the corresponding radians-to-degrees constant. When the second argument would be zero, that rotation goes directly to 90 degrees. This includes negative zero. Rotation X remains zero.

## Sprite fields

Kind 4 selects style 6, kind 9 selects style 8 and the fallback selects style 7. The observed fallback caller passes kind 5. The lifetime is 60 plus the signed remainder of the integer draw modulo 60. The first float draw sets speed. The direction multiplies by that speed with Y negated. Three further draws populate offsets `0x40`, `0x48` and `0x44` in that order. The routine submits the descriptor to `func_15132A4C` and ignores the result.

The field layout follows the [sampled sprite constructor](../../conker/src/game/generated_1368C0.c). Names for fields with uncertain meaning retain their offsets. The tests establish the packed values and call order without assuming how those fields appear on screen.

## Verification

- Explicit branches for the two zero-component checks reproduced the retail load schedule. The 176-byte frame, all 174 words and 25 relocation sites match directly from IDO C. The guard ledger stayed byte-identical.
- The padded object and assembly reference agreed on all nine functions. Five placements passed ten GNU links. The private build, original assembly substitution, independent full-image prediction and ordinary production build agreed without exclusions. All 1,454 other objects and 5,947 other named functions remained fixed.
- The [follow-up tests](../../tools/tests/test_game_ground_followup.py) combine three kinds, three modes, five direction triples and six integer draws for 270 cases. The retail and compiled guest instructions and both 32-bit C builds at `-O0` and `-O2` passed. The native harness checks every descriptor byte, including padding, under undefined-behavior checks. Ten instruction mutations were rejected. Only the two redundant angle loads at word indices 24 and 43 were unvisited in the guest traces.
- The isolated and installed runs each passed 236 tests. The audit rechecked 11,398 unchanged shared files by hash. The ELF stayed the same size. The 710 changed bytes comprise 545 code bytes and 165 symbol and string bytes. All 189,088 protected bytes across 720 owners matched. No further compile was scheduled.
- ELF SHA-256 is `b4ba89c8a466c2aaf41a2d558b0e2a0afea4e9dde17cc6957f1e52b71c30898a`. Private qualification archive SHA-256 is `6a818a4a19d4e8ecea702b0c68c9edff09c5ed842c5da79216051d78b316d861`.

## Checkpoint

The installed count is **5,093 / 5,527 (92.15%)** overall and **4,420 / 4,854 (91.06%)** in Game. Init remains 492/492 and Debugger 181/181. There are 434 remaining differences and zero address drift. Reaching 5,251 requires 158 more matches.

Eight of nine slots in `generated_111670` now match. The [last slot](../../conker/asm/111670.s), `func_150E5810`, has 178 instruction words and two trailing alignment words. The pointer at `0x80089940` is entry 3 in [D_80089934](../../conker/asm/data/22E370.rodata.s). The [retail dispatches](../../conker/asm/15F680.s) at `0x1513300C` and `0x151339B0` pass the float from `+0x110` and the address at `+0x114` as arguments five and six. The first dispatcher, `func_15132DDC`, is still a placeholder. The second, `func_15133894`, matches the full retail slot. Check those fields, the signed vertex triples, the normal published by `func_15049350` and the reflection calculation before assigning credit.

The layout groups two of the helper addresses under `func_150AD8B0`. Use the actual [DADB0 assembly](../../conker/asm/DADB0.s) to distinguish `func_150AD930` (length) from `func_150AD900` (dot product). The callback calls those two entries. The cross product at the start of the layout range is a separate routine.

The sampled PC-port drawroot output still contains an empty follow-up stub. Active host build provenance remains unconfirmed. No host source, Release, saves or separate tools working tree were changed.
