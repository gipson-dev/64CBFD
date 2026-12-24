# Effect creation and scrolling match without guards - 2026-12-24

The two routines in `game_168A90.c` now index the resource byte array using the displacement at offset 0x50 plus 0xF8. This restores the original operand order of each unsigned address addition. The only changes in the compact text are those two words. All symbol offsets and relocations are unchanged.

| Function | Direct words | Frame | Previous recovery |
| --- | ---: | ---: | --- |
| `func_1513BAE8` | 69 / 69 | 120 bytes | [Note 2156](2156-game-fixed-descriptor-factory-match-20261107.md) |
| `func_1513BEB0` | 107 / 107 | 32 bytes | [Note 2160](2160-game-resource-scroll-update-match-20261107.md) |

The scroll slot retains one alignment word. The neighboring texture callback `func_1513BBFC` retains its previous source and guards.

## Verification

Run `python3 -B scripts/verify-effect-resources.py` with the US inputs and SDK32 toolchain.

- The fixed effect factory passed 436 guest cases per body, 72 caller cases, 598 fault prefixes and 100 native cases at each of three optimization levels. The connected creator and copy checks reached all 110 and 11 words respectively.
- The scroll updater passed 90 guest cases per body, 16 angle wrapper cases, 16 dispatcher cases, 137 fault prefixes and 85 native cases per optimization level. Tests cover the inclusive 0 and 4096 endpoints. Sine is modeled. No gameplay or hardware result is claimed.
- Make rebuilt game_168A90.c once. The original and revised sources produced the same four unrelated pointer warnings. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,223 word guards across 1,697 functions and 4,218 guard-free functions (71.31% of 5,915).
