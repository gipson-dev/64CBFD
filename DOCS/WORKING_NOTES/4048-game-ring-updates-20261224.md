# Two ring updates match without guards - 2026-12-24

Both routines now index a pointer to an array of their existing record type. This gives IDO the original operand order for the unsigned base-plus-offset addition while retaining the signed index, wrap test and memory accesses.

| Function | Direct words | Guard removed | Previous recovery |
| --- | ---: | --- | --- |
| `func_15148AF4` | 44 / 44 | +0x40 | [Note 1155](1155-game-wrapped-record-step-match-20261009.md) |
| `func_150B40E8` | 107 / 107 | +0x70 | [Note 2709](2709-game-particle-ring-tick-match-20261125.md) |

## Verification

Run `python3 -B scripts/verify-ring-updates.py` with the local Note 2709 fixtures and SDK32 toolchain. Both functions are frameless. Each relocated compiler output matches the linked ELF and the retail slot.

- Wrapped motion passed 1,896 guest cases, 223 missing-byte tests, 40 connected timer and payload cases and 66,176 native cases. Cyclic inputs were checked only for bounded execution.
- Particle updates passed 2,416 cases per guest stream, 82 fault prefixes and 2,304 dispatcher cases per stream. Native checks used the current 88-byte auxiliary structure with explicit field offsets. The original fixture assumed a 44-byte prefix. All three compiler profiles passed 8,192 cases each, and all seven native controls detected changed behavior. Gameplay was not tested.
- Make rebuilt generated_175250.c and generated_E1280.c once each. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,230 word guards across 1,704 functions and 4,211 guard-free functions (71.19% of 5,915).
