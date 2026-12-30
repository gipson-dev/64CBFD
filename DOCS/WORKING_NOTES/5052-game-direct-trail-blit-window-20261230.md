# Direct Game matches for the trail constructor, framebuffer blit and text window

All 520 words and 29 relocations now match directly. Each source has a named jump to the adjacent block. IDO folds the jump and preserves the original ordering without a new branch in the executable.

| Function | Words | Frame | Guards removed | Scheduling boundary |
| --- | ---: | ---: | ---: | --- |
| [Create table-driven trail effect](../../conker/src/game_2062D0.c#L742) | 144 | 208 | 5 | Check the allocation result before copying the payload |
| [Blit framebuffer tiles](../../conker/src/game/generated_203340.c#L19) | 200 | 152 | 2 | Configure the combiner after pipe sync |
| [Create text window](../../conker/src/game/generated_197C20.c#L59) | 176 | 88 | 3 | Select the bank only for an indirect request |

## Verification

- The [trail verifier](../../scripts/verify-trail-constructor-scheduling.py) now requires an empty guard list and direct equality of raw and fitted bytes and bindings. It replayed 1,040 guest cases, 128 connected cases with the retail callee and memcpy, and 4,096 native cases per profile. All 12 negative controls were rejected. The allocation core remains bounded.
- Privately adapted the [tile blit harness](2865-game-framebuffer-tile-blit-guarded-match-20261204.md) to the current owner. The raw body bound to retail at ROM 0x203340. All 200 words were reached across 944 guest cases. Four native builds (O0, O2, O3 and O2 with LTO) each passed 13,056 cases and six mutations were rejected. These tests check display list output and cursor movement, not hardware rendering.
- Both text window profiles emitted the same retail body at ROM 0x197C60. All 176 words were reached in 120 guest cases per profile. Native and command text tests passed. See [Note 5031](5031-game-text-window-measurement-20261230.md) for the helper model.
- All other raw functions retained their instructions and bindings. The three fitted objects and private ELF matched baseline. Focused production Make preserved 1,475 object hashes, ELF, map, binary and progress CSV. All 5,919 converted functions matched without drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence lives in conker/build/asm-5052-private. No retained assembly or host code changed.
