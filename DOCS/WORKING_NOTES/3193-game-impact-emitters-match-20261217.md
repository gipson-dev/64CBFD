# 3193. Impact emitter setup

On 2026-12-17, `func_151BB61C` replaced a zero-return placeholder in `conker/src/game/generated_1E73B0.c`. This takes the owner to 56 of 57 exact slots. The remaining slot is `func_151BCA90`.

## Behavior and limits

The exact caller `func_1506A724` passes the active flag, positions at `D_800D1560` and `D_800D1570`, slot 255 and context 1. When active, the routine submits effects at the starting position and passes the displacement to `func_150AC9C0`. On a hit it checks the surface and normal, then prepares two emitter records with the reversed direction and the nine-halfword rotation. Two local tables each copy 36 bytes.

The collision query `func_150AC9C0` still returns zero in the decompilation. Its original slot has 617 words. The tests model both hit and miss responses. The other eleven call sites and the incoming call at `0x1506A748` resolve to byte-exact routines. This result establishes the emitter routine's instruction match. In-game hit effects still depend on the collision query and runtime testing.

## Matching details

The 288 words span ROM offsets `0x1E8ACC` through `0x1E8F4B`. IDO emits the complete instruction stream and the 464-byte frame directly. Grouping the two table initializers in a local block puts the floating-point load before both copy loops. Separate field assignments recover the store order.

The scale literal `0.0200000014f` has bits `0x3CA3D70B`. Rounding it to `0.02f` changes one bit. The two checks at offsets `0x2F8` and `0x2FC` bind the compiler's local float to `D_800AA7F4`. Both keep the instruction words intact. The pool bytes match the retail float and the padded object agrees with all 38 original relocations.

## Evidence

- Five pairs of GNU links agreed. All 56 neighboring function payloads stayed unchanged.
- The MIPS simulation exercised all 288 positions in 256 cases, including 128 through the original caller. Eight instruction mutations were rejected. Native 32-bit C matched the reference observations at `-O0`, `-O2` and `-O3`, including emitter fields and table contents. Five native mutations were detected.
- The isolated Make build, assembly substitution link, independent image prediction and production ELF agreed. The 1040 changed bytes comprise 972 code bytes and 68 symbol metadata bytes. The image did not grow. All 1,454 other objects remained identical and 189,088 protected bytes matched.
- Both regression runs passed 456 tests. The new tests in `tools/tests/test_game_impact_emitters.py` cover the caller, instructions, table bytes and the float binding. The shared checks covered 11,474 existing helper and fixture files. The host port, Release artifacts and saves were left untouched.

The production ELF SHA-256 is `702d25a8f868d8c3fc5267de46d3c07b99cfa877180cb5b221fd5370220e8b5c`. The private archive SHA-256 is `114da08e3e62b38ee6a479d91d71fa48395397ef182dac10bda004325459e371`.

## Progress

Total exact C reached **5,157 / 5,527 (93.31%)** and Game reached **4,484 / 4,854 (92.38%)**. Init remains 492 / 492 and Debugger remains 181 / 181. There are 370 differences and zero address drifts. At this denominator, 94 more matches reach 5,251.
