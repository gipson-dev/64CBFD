# Game vertex UV initializer scheduling - 2026-12-28

[initializeAndRotateVertexUVs](../../conker/src/game/generated_142560.c#L3422) (func_1511D9E4) now emits 102 of 120 words directly. This retires 39 of the 57 guards from [Note 2910](2910-game-vertex-uv-initializer-guarded-match-20261206.md).

Each translated vertex adds the signed record translation to the original signed coordinate. Both promote to int and the sum fits before narrowing. Both vertex banks receive the same value. The high byte of the packed field is a signed S span, the next byte an unsigned T span, and the low half a signed angular rate. IDO coalesces the three source expressions into a single load per path. The double coefficient and the rounding of angular speed to float are unchanged.

The remaining register differences involve the vertex byte offset in v0 versus v1, the packed word in v0 versus t1, and T extraction in t9 and t1 versus t0 and t9. The verifier checks all 18 field edits by instruction and compares the 48-byte frame, eight relocation sites and complete fitted bytes with the existing build.

## Verification

- Run `python3 -B scripts/verify-vertex-uv-initializer-scheduling.py` under WSL with the production build, US image and private N262 fixtures. The two compiled mutation tests referencing the former packed local now use the corresponding record expression.
- All 692 guest cases passed, including eight quiet NaNs. The original, raw and fitted streams each covered 119 reachable words. Word 82 is an unreachable spill. The 192 caller scenarios exercised both callback sites and all 127 dispatcher words. Bounded providers model allocation and rotation. Volatile return registers can differ.
- The SDK32 harness passed 2,784 executions across 348 distinct finite cases, two routes and four profiles including LTO. Eight compiled mutations were detected. Gameplay and hardware were not tested.
- All 80 neighboring raw functions retained bytes and relocations versus 552182919. All 766 native aliases are distinct. Existing duplicate Make recipes and unrelated native return warnings remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
