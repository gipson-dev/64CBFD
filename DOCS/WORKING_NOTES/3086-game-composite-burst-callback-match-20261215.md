# 3086. Composite burst callback

2026-12-15 · N448 · `func_150F85A0` · [source](../../conker/src/game/generated_124920.c)

## Result

The previous three-word return-zero stub now submits two effects at the actor's position plus 50 on Y. The linked routine matches 171 of 171 retail words at 0x150F85A0 through 0x150F8848 (ROM 0x125A50 to 0x125CFC, end exclusive). IDO emits 168 words directly. Three expected-word guards reorder independent stores. No words were added or omitted.

## Calling convention and behavior

- The [table](../../conker/asm/data/22AC10.rodata.s) contains this callback at D_80086694[25], address 0x800866F8. The assembly dispatchers `func_1505B9C4` and `func_1505C1E4` call through register t9 at 0x1505BD94 and 0x1505C6F4. Each passes context, actor and a pointer into its stack frame. The callback reads only the actor and neither caller consumes a return value. Both dispatchers match their retail slots.
- A 208-byte frame holds the position, six-byte header, truncated coordinates and 116-byte composite packet. The first draw from `func_150ADA20` selects a header value from 5 through 13. The second selects 90 through 120 for `func_151602C0`. Both remainders use the unsigned result. The final call submits the floating position to `func_15152B38` with mode 255 and extra argument 1.
- The matching layout also appears in [the attachment preset](../../conker/src/game/generated_11C2B0.c) and the [consumer](../../conker/src/game/generated_17CAF0.c). All 112 meaningful bytes are written. Offsets 0x59–0x5B and 0x6B are padding. No name for the visible effect is assumed.

## Verification

1. The first source ordering differed in 54 words. Initializing packet fields in offset order left only the Z coordinate and two header stores. The [guards](../../conker/retail_word_patches.us.csv) at +0x38, +0x3C and +0x44 preserve the original three words as a permutation around the unchanged first JAL. All stores finish before entering the callee. Both padders rejected each altered expected word.
2. The complete mixed C and assembly owner retained the other 16 functions and its constant pools. Five placements and 15 GNU links covered the raw object and both padded objects, including HI16 carry boundaries. Twelve relocations reference four floats and three callees. All three providers are byte-exact.
3. The [test](../../tools/tests/test_game_composite_burst_callback.py) compares the retail and raw MIPS callback with native 32-bit C using 125 coordinate and random input combinations. It checks the call arguments, unsigned remainders, register preservation and packet fields. The caller return PCs are supplied to the emulator. The dispatchers themselves were checked statically. The native harness caught 15 behavior mutations in each run.
4. Both isolated and installed suites passed all 78 tests. Both shared checks passed. 11,356 unchanged shared helpers and fixtures were fingerprinted. The standalone tools checkout remained untouched. The initial test fixture needed three initial argument values to preserve the guest register array size.
5. Private Make and ordinary production Make each compiled one owner. The other 1,454 objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. The independent link and prediction covered every byte. Of 611 changed bytes, 527 belong to code and 84 to symbol metadata (40 in .symtab and 44 in .strtab). The audit resolved nine reordered names and one size change. The map matched and the next Make plan scheduled zero compiles.

Production ELF SHA-256 `776c08aeef1b745b80997e3c1a0f0ff48c60d96dfc07ebc5eb256f6d15ff2fd6`. Private evidence archive SHA-256 `13a9089c2f1b2f87fa3fa6c56a3882ab452cdc1476769ae01d9978894d03178d`.

## Status and next work

Total **5,048 / 5,527 (91.33%)**, Game **4,375 / 4,854 (90.13%)**, Init 492 / 492 and Debugger 181 / 181. Address drift is zero. There are 479 remaining differences and 203 more matches reach 5,251.

The sampled host output contains empty stubs for the callback and both dispatchers. Active host provenance and gameplay remain unverified. No host source, saves or Release artifacts changed.

Next inspect `func_150F6DE4` in `generated_124260.c`. Its three providers are exact. Its direct caller `func_1509D180` still differs, so verify the interface at 0x1509D2D8 before relying on the caller's C.
