# Mesh scroll and joint pair - 2026-12-22

### Mesh texture scroll

func_150ED638 clamps each input to [-45, 45] and applies the negated values times seven as texture-coordinate offsets to two mesh parts. Actor 0x28 reverses their order and updates 124 vertices per part. Other actors use 28. All 68 words and both calls to func_15062FC0 match directly.

The MIPS harness ran 2,688 cases with a controlled receiver and 62 with the linked vertex updater. The latter covered both buffer banks, the call sites at 0x150EDFF8 and 0x150FDD68, and the untouched vertices around both spans.

### Joint pair

func_151AF4D0 skips missing actors, missing palettes and actors with the low nibble of byte 0x74 set to 15. It transforms two points from the selected 28-byte record with one joint matrix and passes them to func_15135DD0 with a randomized multiplier. Its caller func_150265CC limits the index to the 27 entries starting at D_800A9DF0, resetting out-of-range values to zero.

The MIPS harness ran 1,280 cases from the linked caller at 0x15029598, using all 256 selector bytes and the linked transform with translated floating-point matrices. The random source and final receiver were controlled. All 57 words and eight relocation bindings match directly. The three zero words after the assembly end label remain alignment.

### Verification

Each function passed 131,072 native 32-bit calls across two optimization levels and rejected 16 mutations. The ELF and generated_1D92F0 object matched the predicted change to the size of func_151AF4D0 from 240 to 228 bytes. The other 1,474 objects, both linked slots, map, guard CSV and 189,088 protected bytes were unchanged. All 5,663 converted functions matched with zero address drift. Of these, 3,957 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
