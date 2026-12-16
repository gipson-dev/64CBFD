# 3109. Paired effect constructor, 2026-12-15

`func_151994B8` in [generated_1C2C60.c](../../conker/src/game/generated_1C2C60.c) now matches **223 of 223 words** at `0x151994B8..0x15199834` (end exclusive), US ROM offset `0x1C6968`. IDO emits the full body with 211 words in their retail positions. Twelve [expected-word guards](../../conker/retail_word_patches.us.csv) restore instruction order during padding. The previous zero-return placeholder differed in 219 positions. Conversion totals stay fixed.

## Caller evidence and behavior

The four current callers still contain placeholders. The original call sites at `0x1506F50C`, `0x1506F8A8` and `0x15070C00` pass `(0, sp+0x1C, 255, 0)` and forward the return register. At `0x1519CD30`, the caller passes `(8, sp+0x28, owner[0x0C], owner[1])`, tests the returned pointer and reads its payload at offset `0x98`. These windows establish the argument order used here.

The constructor requires an owner with a matrix bank. It copies a 76-byte header, transforms two local points through the selected matrix and takes the first transformed point as the creation position. The two 68-byte blocks and the final 60-byte block follow the header in the payload. Input flag bits 1 through 3 survive, bit 4 moves to bit 5 and bit 0 requests a child.

On success the constructor copies 340 bytes to the captured payload, sets its sound handle and invokes the setup callback if present. Both callback indices use signed `-1` as the disabled value. The child decision and parameters are read again after setup. The child pointer goes to the originally captured payload even if setup changed the owner's payload pointer. The reconstruction leaves uninitialized fields unwritten, as in the original.

## Verification

- The frame is 480 bytes with eight relocation sites. Both padders reproduce retail. Words 51 through 62 reorder independent address setup and point-copy operations. All 13 pairs whose order changed passed register and stack dependency checks. No relocation, branch or delay slot moved. Both padders rejected each corrupted guard input.
- Fifteen GNU links tested five placements. The compact and padded objects each resolve the local child helper at their own offset. Its call was checked against both addresses. All four direct providers match their complete slots.
- The [owner manifest](../../tools/experiments/game_particle_ring_state_15199a10_owner.json) covers 69 functions. All 68 neighbors retained their bodies and relative relocations. The binder rejected changes to 128 pool bits, 223 target words, 68 neighboring entries and eight relocation sites, plus two swapped profiles.
- The [constructor test](../../tools/tests/test_game_effect_constructor.py) exercises 408 cases with missing matrices, failed creation, signed callback sentinels, flag combinations and callback mutations. Retail MIPS and unguarded MIPS produced the same observed results. Native 32-bit C passed the corresponding checks. Providers were intercepted. Gameplay and hardware behavior remain untested.
- Isolated and installed runs each passed 155 tests and detected 16 deliberate source changes. Both tool checks passed. The comparison covered 11,377 unchanged shared files.
- The ordinary production build, independent reference link and complete image prediction agreed. Of 759 changed bytes, 719 are in the target, 19 in the symbol table and 21 in the string table. Two symbol names exchanged positions without moving either address. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed fixed. The next dry run required zero compiles.
- Production ELF SHA-256 is `5e96aeb66d9cb17f11004faf0dbfcb4a9b2de4012b5110835e69a3b85a3e770b`. Private qualification archive SHA-256 is `5f88291c43f993da8d328ad585bb9f0e72aeab838a40f37599ccaffbc1ef5238`.

The production recount gives **5,071 / 5,527 (91.75%)** overall and **4,398 / 4,854 (90.61%)** in Game, with zero address drift. There are 456 differences and **180** more matches reach 5,251.

The sampled PC output has empty bodies for the constructor, four callers and three Game providers. Its use by the active host build remains unverified. Host files, Release artifacts and saves stayed untouched.

## Next

Start with `func_1506F1A8` in [game_981E0.c](../../conker/src/game_981E0.c). It differs in 222 of 223 words. Its only direct call is the newly matched constructor. The direct caller scan found no incoming JAL. The ROM and linked table both place it at `D_80086150[9]` (`0x80086174`). The two exact dispatchers `func_15071D38` and `func_1507B884` invoke a `void (*)(s32)` at `0x15071D60` and `0x1507B8C4`. The routine saves the opcode at `sp+0x138` and never reloads it before reusing `a0` for the constructor. Start with `void func_1506F1A8(s32 unusedOpcode)` and preserve the owner’s existing jump table and float pool. Compare the related descriptor builders `func_1506F54C` and `func_15070898` at indices 12 and 73. None of these callers or the private `func_15043384` candidate has received credit.
