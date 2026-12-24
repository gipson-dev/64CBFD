# Localized and angular trail emitters match directly - 2026-12-24

The emitters in `generated_17CAF0.c` now compile directly with the original 184-byte stack frames and velocity buffers at sp+0xA8.

| Function | Earlier recovery | Direct words | Guards removed |
| --- | --- | ---: | ---: |
| func_15153CCC | [Localized trail](1992-localized-trail-factory-guarded-match-20261102.md) | 147 | 8 |
| func_15153F18 | [Angular trail](1993-angular-trail-factory-guarded-match-20261102.md) | 168 | 16 |

IDO evaluates the draw arguments left to right. The native branch sequences the draws explicitly to preserve RNG order across compilers. The channel comes from the low byte of argument four. The trigonometric input and trail settings keep the existing pointer interfaces.

Each emitter uses 1.7f twice. IDO emits a separate constant for each function in the same pool. The build now checks both 0x3FD9999A words, padding, function extents and all pool references before binding the section at D_800A5FFC. This is a data-layout check. Neither routine has instruction patches.

## Verification

Run `python3 -B scripts/verify-trail-factories.py` in the US build environment. With a compact object argument the script checks the pool only.

- All 315 instructions matched after relocation. The guest oracles checked 256 cases per function and 651 total requests, including mutations and the full 18-argument submission interface. The helper calls are modeled.
- The private native harnesses used the current bodies and 1.7f reference value. Both passed 256 cases at each of -O0, -O2 and -O3 with UBSan. Individual one-bit corruptions of either literal were rejected by the pool check.
- Production rebuilt one of 1,475 objects. The only padded text difference was the angular emitter's load addend changing from 0 to 4. Its HI16 and LO16 now refer to D_800A5FFC + 4, the same address as D_800A6000. The other 1,474 object hashes were identical.
- The linked ELF changed only in .symtab and .strtab. All 20,292 decoded symbols, including multiplicities, matched. Every byte outside those tables, the map, extracted image, progress files and 189,088 protected Game data bytes matched. The new ELF SHA-256 is `a61992a80e93ca1e3ab88b487af7871feb58928d8f983619269e5b3e761a7527`.
- The inventory verified all 541 original slots with 136 retained in assembly. All 5,915 linked C functions match. The rebuilt 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,678 word guards across 1,787 functions and 4,128 guard-free functions.
