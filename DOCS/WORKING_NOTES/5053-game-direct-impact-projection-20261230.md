# Direct Game matches for dual impact and filtered projection

Two compiler scheduling changes recover 344 words and 42 relocations directly. IDO folds each adjacent jump without adding a machine branch.

- [submitDualImpactEffects](../../conker/src/game/generated_EC420.c#L503) now writes both shared scales before the flags and five bytes of the second packet. The boundary follows the scale load. This removes the last eight guards from the 185-word function with its 240-byte frame. See [Note 2648](2648-game-dual-impact-preset-guarded-match-20261123.md).
- [drawFilteredProjectionLists](../../conker/src/game/generated_61D10.c#L602) starts the record scan in a separate block. IDO now assigns the retail saved registers for the color components and segment address. This removes the last ten guards from the 159-word function with its 32-byte frame. See [Note 2601](2601-game-projection-filtered-draw-guarded-byte-match-20261120.md).

## Verification

The [impact verifier](../../scripts/verify-150c01dc-impact.py) checks the two stores in their retail positions. The [projection verifier](../../scripts/verify-projection-lists.py) requires direct equality without applying the previous register permutation.

- Impact replay covered all 185 words with 128 fixtures per stream, 306 interrupted accesses and 64 cases per stream across two indirect caller windows. The native harness passed 8,192 cases per optimization level and rejected eight mutations. Both effect consumers are modeled.
- Projection replay covered 592 cases including 72 public aliases and 47,074 ordered public stores. The opaque branch at words 106 through 110 was unvisited. Native checks passed 520 cases per optimization level and rejected three mutations.
- Both native harnesses ran at -O0, -O2 and -O3. These checks do not establish hardware rendering or gameplay behavior.
- Both raw owners preserved their nine other functions. Fitted objects and private ELF were identical to baseline. Production preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5053-private. No retained assembly or host code changed.
