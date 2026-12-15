# 3085. Two-endpoint motion callback

15 December 2026

## Result

[generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c) replaces the zero-return placeholder for `func_1519C26C`. The callback returns one after advancing the start and end positions. The US slot spans `0x1519C26C` through `0x1519C4E3`, starting at ROM offset `0x1C971C`. All 158 instructions match directly from C under the existing IDO 5.3 profile. The frame is 88 bytes and the six relocations reference three global timing values. No new guards or padding words were needed.

## Callback and arithmetic

[The record dispatcher](../../conker/src/game_169510.c) reads byte `0x70` and uses it to select a callback in `D_80089CB8`. [Entry 31](../../conker/asm/data/22E730.rodata.s) at `0x80089D34` contains `0x1519C26C`. The indirect call at `0x1513D058` passes the record pointer in `a0`. Returning one preserves any prior removal request. The whole 195-word dispatcher matches retail.

The record holds two positions at `0x34` and `0x40`. Their velocities begin at `0x110` and `0x11C`. The callback saves both original velocities and adds the same vertical acceleration times the step to both Y components. Each positive tick multiplies the two velocity vectors by their separate damping factors. Zero and negative tick counts skip damping but still apply acceleration and integrate the positions.

For each component, the callback scales the change in velocity by `D_800BE9A8`. It then adds the initial velocity times the step plus half the scaled change times the squared step. Keeping the signed counter local to the damping loop recovered the retail branch and delay slot. The earlier version filled that slot with the next load and used a branch-likely instruction.

## Qualification

- The [motion test](../../tools/tests/test_game_segment_motion.py) covers 200 input combinations and 400 bounded dispatcher runs. It checks both incoming removal states, negative and positive tick counts, independent damping, single-precision arithmetic, all 158 instruction positions, preserved registers, return value and write bounds. The 32-bit native fixture checks every word of a 320-byte record. This exercises the dispatch window and callback. It does not execute the entire parent loop.
- Both the isolated and installed runs passed 76 focused tests and rejected 15 behavior mutations. The two tools namespaces passed their shared checks. The audit also verified 11,354 unchanged files without disturbing the separate tools checkout.
- The original [owner manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) rejected the changed compact object. The replacement pins all 69 functions, full compact text, relocation locations and source hash. The other 68 function bodies and relative relocations are identical. The literal for `func_151987CC` remains `0x451C4000` with 12 zero alignment bytes. The existing checker rejected all 73 negative controls, including a stale manifest in each direction, each individual function digest, the literal and a missing relocation.
- Both padders and 15 GNU links across five placements agreed. Ordinary production Make, private Make and independent whole-image prediction matched with zero exclusions. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. Of 479 changed ELF bytes, 477 belong to the callback and 2 reflect the symbol size change from 12 to 632 bytes. No symbols moved. Seven whole-image mutation checks passed. A dry run requested zero further compiles.

ELF SHA-256 `0e2928d9af89a9591018f1fc150fbbce3576190372ed7cd57a91a2374df8483f`

Private evidence archive SHA-256 `7eefdb1a95abe3ceedf58ccc9ffe91b0cd7208f62027a11aba7506f137485884`

## Renderer review

The earlier `func_1516D738` handoff identified the [two table entries](../../conker/asm/data/22FF90.rodata.s) at `0x8008B858` and `0x8008C99C`. The three direct callees are now exact. The mode-cache hit still branches past both writes to `sp+0x5C` before reading that word at `0x1516D874` and passing the result into the render mode. This confirms the control-flow concern in [Note 1395](1395-packed-fade-scale-callback-and-renderer-deferral-20261015.md). Its previous seeded experiments were reviewed. There is still no defined source for the inherited value on that path. The renderer stays unchanged and uncredited.

## Status

Total **5,047 / 5,527 (91.32%)**, Game **4,374 / 4,854 (90.11%)**, Init 492 / 492, Debugger 181 / 181. Address drift is zero. Of the 480 remaining differences, another 204 matches reach 5,251.

The sampled PC generated file has empty bodies for the callback, dispatcher and neighboring tick callback. Its relationship to the active host binary is unverified. No host files, saves or Release artifacts changed. Gameplay and hardware behavior remain untested.

Next inspect the 171-word `func_150F85A0` in `generated_124920.c` and its four direct calls.
