# Matrix selection and projection match without guards - 2026-12-24

Indexing each matrix table through a pointer to a byte array lets IDO emit the retail operand order for four address additions. The actor selector still chooses a 64-byte matrix. The projection child still reloads the view base after guPerspectiveF and uses a 0x180-byte view stride.

| Function | Direct words | Removed guard offsets | Previous recovery |
| --- | ---: | --- | --- |
| `func_15133A94` | 65 / 65 | +0xA4, +0xC4 | [Note 2034](2034-game-selected-actor-matrix-copy-guarded-match-20261103.md) |
| `func_1510B5F8` | 38 / 38 | +0x40, +0x74 | [Note 1374](1374-view-projection-family-matrix-child-and-native-qualification-20261014.md) |

## Verification

Run `python3 -B scripts/verify-matrix-addresses.py` with the local ROM, ELF and 32-bit toolchain. Both relocated compiler outputs match the linked and retail slots.

- Actor selection passed 1,048 guest cases, 16 helper mutation cases and the indirect caller check. Native tests passed 518 cases at each of O0, O2 and O3 with six negative controls.
- Projection passed 128 guest cases, 324 connected caller cases and 216 native cases per profile at O0 and O2. The controls detected a cached base, a changed scale and swapped field-of-view arguments. The SDK calls were modeled. Gameplay and hardware floating-point behavior remain untested.
- Make rebuilt generated_15F680.c and generated_138520.c once each. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,219 word guards across 1,695 functions and 4,220 guard-free functions (71.34% of 5,915).
