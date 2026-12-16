# 3156. Surface particle constructor

On 2026-12-16, `func_1519203C` in [generated_1BF090.c](../../conker/src/game/generated_1BF090.c) replaced a zero-return stub. All 716 bytes match the US ROM at `0x1BF4EC..0x1BF7B8` (end exclusive). Seven of the eight functions in this file now match.

## What the function does

The constructor takes 13 arguments. It copies position and velocity into a 112-byte descriptor, adds 18 to the lifetime, and prepares a 40-byte payload. Four integer draws supply two flags and two seeds. The variant selects a byte-returning callback from `D_8008FCD0`. Two further unsigned draws determine rates from 5 through 10, then two floating draws set dimensions. An 18-byte triangle and the variant occupy bytes 20 through 38 of the payload. Byte 39 retains the previous stack contents.

The factory wrapper `func_15130374` receives the slot and context. Failure returns null. Success copies all 40 bytes to the new object's offset `0xA8`. The factory also clears offset `0x9C`. The retail call at `0x15191FA4` belongs to `func_15191D54`, which still has a stub in this build. The descriptive name reflects the data and call pattern. The appearance of the effect has not been verified in gameplay.

## Matching evidence

- IDO emitted 179 words and a 200-byte frame. 148 words matched directly. The [ledger](../../conker/retail_word_patches.us.csv) adds 31 checked changes to temporary register fields. No instruction insertion, omission or relocation override was needed. The register audit covered 80 reads and six calls across the renamed region. Each single missing rename failed a control.
- The padded object preserves 16 relocations, the pools, and every other slot in the 3,040-byte file. Fifteen GNU links compared three object forms at five placements. Ten direct calls resolve to the two random helpers, factory wrapper and memcpy. The indirect call at `0x151921BC` has 12 table entries for 11 distinct functions.
- The [regression tests](../../tools/tests/test_game_surface_particle.py) exercise both outcomes for all 12 variants, aligned and halfword-aligned triangle sources, and the retail caller's argument setup. Across four code forms, 72 guest cases agreed on calls, memory and access traces. Nine interrupted triangle accesses and four instruction mutations provided additional checks. The guest connects the original wrapper, factory and memcpy, with controlled random values, callback returns and allocation outcomes. Native 32-bit tests checked 24 cases at each of `-O0` and `-O2`. The native checks exclude the uninitialized tail byte.
- The isolated and installed suites each passed 351 tests. Both tool views passed shared checks. 11,422 existing helper and fixture files were rehashed. The separate tools checkout retained its local changes.
- Production Make ran one IDO compilation. All 1,454 other objects and 5,947 other named functions stayed fixed. The full ELF agreed with the independent prediction. Of 571 changed bytes, 546 were in this routine and 25 were symbol and string metadata. All 189,088 protected bytes matched and a follow-up dry run scheduled no compilation.

| US build | Exact | Still different |
| --- | ---: | ---: |
| Total | 5,120 / 5,527 (92.64%) | 407 |
| Init | 492 / 492 | 0 |
| Game | 4,447 / 4,854 (91.62%) | 407 |
| Debugger | 181 / 181 | 0 |

Zero address drift. The 95% threshold is 5,251 matches, 131 away.

Production ELF SHA-256 `02b1ea0e07e145fc4c4c76f3de67d5edaafc890cdd4f3596663b3560cd2019e5`

Private qualification archive SHA-256 `acb3e270f7a4e880b6b385ccd257aea23b4a4b6b4d37fb7dc01b789d8adc1398`

## Remaining work

Trace the indirect entry to `func_15191D54` and its ten direct calls. Only the original argument window has been exercised here. The sampled PC-port scene output still contains a stub, and its relationship to the active build is unverified. The port, Release build and saves were left alone.

The separate `func_151B3FDC` arc review found two incomplete forms. The version preserving the observed reads takes 740 bytes in a 712-byte slot. The version fitting the slot misses a read on early return and two limit reloads on fallback. Neither received credit.
