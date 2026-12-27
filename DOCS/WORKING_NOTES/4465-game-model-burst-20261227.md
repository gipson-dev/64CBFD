# Randomized model burst matches directly

[emitRandomizedModelBurst](../../conker/src/game/generated_17CAF0.c#L1225) (func_15152190) matches 228 words and 16 relocations directly. All 69 guards from [Note 2965](2965-game-randomized-model-burst-match-20261210.md) are gone, including the insertion of a scheduling word at index 177.

The counter precedes the 124-byte descriptor, which starts at sp+112 in the 240-byte frame. The selected resource index lives only in the block between the position update and model submission. That scope recovers both call schedules. The resource is loaded before the final floating draw. The scale parameters and selected table entry are read afterward. Native compilers explicitly sequence the draws before live reads while IDO uses the existing inline draw macros.

## Verification

Run `python3 -B scripts/verify-model-burst.py` from the repository root after linking. The test checks fresh compiler output, fitted relocations and the linked slot against the US image. The 15 direct call sites agree with the previous census across 14 callers. This run checked the sites without executing all callers.

The guest oracle passed 692 cases with 1,061 model records, covering all 223 non-trap words. The five division traps were checked by byte comparison. The SDK32 harness passed 476 cases per profile at -O0, -O2 and -O3 with strict aliasing, LTO and UBSan. The harness uses the installed descriptor type in both translation units and checks the position pointer against the first struct17 member. Tests cover empty inputs, live table mutations, persistent descriptor fields and allocation failure. Providers are modeled and no gameplay test ran.

The private 41-function object and all 1,475 production object hashes matched the prior build. ELF, map, extracted binary and progress CSV stayed identical. The entire 67,108,864-byte US ROM matched by comparison and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing Make recipe warnings remain.

The 88,419 guard rows cover 1,037 Game, 57 Init and one Debugger function. All 5,919 linked C functions match with zero drift. The retention audit still accounts for 132 assembly slots.
