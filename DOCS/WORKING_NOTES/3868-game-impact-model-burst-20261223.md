# Impact model burst - 2026-12-23

func_15151D6C constructs a basis from a triangle and returns immediately if the basis helper fails. It normalizes the three vectors, flips the normal when it points against the supplied direction, and multiplies it by 1,000. The burst uses a radial sample in that plane, three rotation draws, a shared model and scale index, two drift draws, gravity and a duration draw. The two callers supply positive table sizes and valid range divisors.

## Caller and compiler evidence

The direct calls at 0x1510582C and 0x151BBA7C belong to func_1510558C and func_151BB61C. The first supplies one model and one scale and ignores the return register. Its old pointer return declaration is now void. The second supplies nine model IDs and nine float scale values stored in word tables. No aligned function address literal was found in the decompressed image.

Both burst functions share the same 0x7C-byte descriptor. Its position now uses struct17 so the impact burst can copy the vector as a unit. The neighboring func_15152190 still passes the same three floats to the polar helper. Declaring the scale sample above the descriptor and limiting the variant index to the paired lookup recovered the stack layout and call scheduling. IDO emits all 265 words and 20 relocations with a 0x130-byte frame and no new guards.

## Verification

Each of the retail, raw relocated and padded versions passed 1,536 MIPS cases at the two seeded call instructions. Tests used the retail geometry and radial helpers, both sets of model and scale data, controlled random draws and intercepted factory calls. Assertions covered duplicate vertices, both normal orientations, zero through three iterations, the entire descriptor including unwritten bytes, and the forwarded arguments. These tests do not cover entire callers or visible effects.

Native 32-bit tests passed 768 cases each at -O0 and -O2. Both detected incorrect normal scaling and a fixed scale index.

The production build recompiled generated_17CAF0 and game_131F30. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,782 word guards, unchanged. All 5,812 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 239 assembly functions occupy 202,964 bytes, including 99 frames for further caller and ABI review.
