# Game main resource loader - 2026-12-28

[loadMainResource](../../conker/src/game/generated_6A3D0.c#L50) (func_1503CF20) now emits 268 of 274 words directly. The loader clears the status before allocating. If allocation fails, it sets bit zero and returns immediately. No pointer has been published at this point. Later failures still release published resources.

IDO now emits the branch and delay slot at offsets 0xB0 and 0xB4 directly (100000DB and 24020001). The six remaining guards cover register choice and argument moves in the two cleanup paths. All 47 relocation bindings match. The compiler flags and full Make plan are unchanged.

[Loader verification](../../scripts/verify-main-resource-loader.py) passed 1,021 guest cases, 30 mutations and 6,048 native cases per profile at -O0, -O2 and -O3. The native harness rejected an incorrect allocation failure result and a missing free. All 14 neighboring functions retained their raw code and bindings against 65e110b99. The name inventory verified 804 symbols.

The independent link and production rebuild preserved the ELF and its 20,292 symbols. All 1,475 fitted objects, the map, binary and progress CSV matched the baseline. The recount found 5,919 exact functions without drift. The assembly audit retained 132 entries. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
