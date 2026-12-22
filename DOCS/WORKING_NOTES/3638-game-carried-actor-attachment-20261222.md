# Carried actor attachment - 2026-12-22

Two direct C matches replace the last assembly references in their respective source files. Both use the existing IDO profile and add no word guards.

| Function | Extracted offset | Instructions | Alignment words | Frame |
| --- | --- | ---: | ---: | ---: |
| [func_151B5BA0](../../conker/src/game/generated_1E3050.c) | 0x1E3050 | 18 | 2 | 24 bytes |
| [func_151B4FE0](../../conker/src/game/generated_1E2180.c) | 0x1E2490 | 49 | 0 | 80 bytes |

## Call chain

The direct call at 0x15072728 in [func_1507266C](../../conker/src/game_981E0.c) passes the owner and the initialized carried actor. See [Note 1951](1951-carried-actor-initializer-guarded-match-20261101.md). The first ID check short-circuits access to the second actor. Owner ID 0x53 and carried ID 0x16 select the call at 0x151B5BD0 with slot 255 and context 1. These are the only direct calls to the two targets found in Game text.

The callee returns null for a missing actor. Otherwise it submits an OwnerEffectDescriptor1E2180 to func_1513418C and forwards the result. The identity comes from actor byte 0x3B. Attachment 2 uses vector (0, -27, 16), the two original floating constants, duration 300, flags 2, kind 9, callback -1 and mode 8. Declaring the result pointer before the descriptor places the descriptor at sp+0x1C and restores the original frame. The local order matters to IDO.

## Verification

The compact instructions were relocated independently against the retail addresses. The gate uses one call relocation. The descriptor uses two high/low pairs and one call. Both slots matched completely, including the two trailing alignment words. None of the existing guard entries targets these functions.

- 300 MIPS cases ran from the actual initializer through both routines with a controlled effect submission endpoint. Another 256 cases checked aliasing and short-circuit access using an unmapped second pointer for rejected owners.
- 240 direct descriptor cases verified null handling, the written fields, argument widths, context, allocator failure and pointer forwarding. Reserved bytes were excluded from field assertions.
- Native 32-bit checks at -O0 and -O2 covered every pair of actor IDs and all 256 identity bytes plus a null input. All 20 mutation controls were detected. These checks do not establish visual gameplay behavior.

Against f5749b91, only the first owner object changed among 1,475 inventoried objects. The original assembly symbol counted two trailing zeros. The new ELF symbol ends at the return delay slot. Changing only st_size from 80 to 72 in the frozen object and ELF reproduced both files byte for byte. The second conversion preserved all objects and the ELF. The map, 189,088 protected data bytes, compiler settings and guard ledger stayed unchanged. Each build changed one language field in the combined and Game progress reports.

The additional integration run loaded .game and .game_data from the current ELF after comparing both with the extracted reference. The older local build/conker.us.bin dated 2026-11-13 has a different size and is not a current reference. The final ELF SHA-256 is e1421807a59e5795febb927f4ce1d4057d756f91a0df8a618f4af5fc37f8ee43. The [US verifier](../../scripts/verify-us-rom.py) confirmed the extracted image and all 67,108,864 cartridge bytes after each build. The cartridge SHA-1 is 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Open work

The [projectile spawn candidate](3637-game-projectile-spawn-investigation-20261222.md) remains private. Reusing a direction buffer for a model point moved the low spill to 0x50 instead of 0x48. The original candidate was restored and its 2,160 paired cases and six controls passed again. The next independent Game candidate to check is func_1515A920, which queries record 0x13 and writes a pointer only on success.
