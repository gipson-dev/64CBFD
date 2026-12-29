# Game owner ray stack layout

[createOwnerRay](../../conker/src/game/generated_11C2B0.c#L595) (func_150EFEC8) emits 74 of 137 words directly. [Note 2948](2948-game-owner-ray-constructor-match-20261208.md) explains the packet sizes and the owner snapshot.

Declaring the result first recovers both instructions at words 130 and 131 that save and restore the pointer across memcpy at sp+0xF4. Word 53 previously matched the stack address for a different -1 field. Reorder equal-value assignments so that every store now targets the same semantic field as retail. This requires guarding word 53 and removes the two result guards. A trial with five fewer guards matched unrelated fields at the same addresses and was rejected.

The [regression](../../scripts/verify-owner-ray.py) checks the original call at 0x150EF330, the result spill, all eight bindings and every offset. The 58 descriptor and payload references move by +0x10 in the fitted object. Five owner-link references move from sp+0xE8 to sp+0x34. The compiler still uses complete 88-byte and 108-byte objects within the 248-byte frame. The other 41 functions are unchanged.

The private Note 2948 tests used updated raw stack addresses. Retail, raw and fitted streams passed 208 direct, 52 caller and 48 connected cases each. All 137 instructions ran. The connected replay used the original selector, RNG, factory and copy code with a modeled allocator. Native checks passed 84 cases each at -O0, -O2 and -O3 and rejected six mutations. Padding was coupled or masked. Precise raw fault behavior was not established.

The accumulator trial for func_1515B21C reversed the first two literal pool entries. Keep the production order and the existing pool checker. A follow-up screen of 817 variants including the baseline found no reduction. The original 101 guards and 29 protected direct words passed all 606 regression cases.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
