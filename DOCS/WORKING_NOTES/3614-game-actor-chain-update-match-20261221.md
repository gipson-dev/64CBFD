# 3614. Actor chain update, 2026-12-21

`func_1503B9BC` in `conker/src/game/generated_68C70.c` replaces a zero-return placeholder. The direct call at 0x150345CC in `func_1503453C` passes the actor slot as a signed word and ignores the result. The recovered void signature agrees with the caller declaration.

## Behavior

The updater shares an 80-byte record with the allocator and renderer. It reads translations from bones 24 through 27 while simulation is disabled. When active, it combines speed, camera-relative swing and idle motion, then relaxes four segments, limits their angles and restores each length before calling `func_1503CB98`. The C body initializes the blend to zero outside mode 2. Retail only initializes it in mode 2, the only mode in which the renderer consumes it. The C path assumes valid actor slots and nondegenerate directions.

## Verification and limits

- IDO emits 1,143 words, a 0x150 frame and all 17 calls at their retail offsets. **491 words match directly.** The production result depends on 652 expected-word guards. These include register allocation and scheduling, reset-byte address folding, rebased cursors, stack spills, component reloads and the unused blend initialization. The derivation validates the compact payload and its relocations before applying any adjustment.
- Tools commit `c7458666` provides the derivation, symbolic loop comparison and guest/native checks under `tools/experiments/game_chain_1503b9bc_*`. The symbolic comparison checks 512 combinations of loop decisions, modes and length tables, with disjoint memory, a pure angle helper and commutative floating-point adds and multiplies. It does not establish NaN payloads, instruction timing or hardware behavior.
- The unadjusted MIPS code and retail agree in 2,048 synthetic cases, including 1,246 renderer entries and 60,270 external stores from the updater. The harness exercises the retail renderer with simulated allocation, random and matrix-builder callbacks. Native -O0 and -O2 each reproduced 339,352 bytes with guest math replay. Live gameplay was not tested.
- The four neighboring functions retain their bytes and relocations. The final 4,572 bytes match ROM [0x68E6C, 0x6A048). Independent prediction, isolated Make and production agree on ELF SHA-256 `20c9e96c4854dcc7888e7a8b2fdac61f07aa83712452265c8b5f5faaef909af0`. The audit covers 1,455 objects, 5,914 other sized functions and 189,088 protected data bytes.
- The production recount gives 5,499 / 5,510 (99.80%) overall and 4,826 / 4,837 (99.77%) in Game. All 11 remaining differences are in Game with zero address drift.
