# Direct IDO matches for PI and audio callers - 2026-12-24

Eight stack-layout guards are gone. All three Init routines already counted as converted and linked exact.

| Function | Source change | Words | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: |
| func_100046E4 | Use the thread-selected queue address directly for DMA and receive. Keep the typed message aggregate. | 74 | 7 | 4 |
| func_1000DE1C | Declare the three collected IDs after the scalar locals. The array starts at sp+0x34. | 42 | 4 | 2 |
| func_1000FE88 | Index the record array directly. Reload flags after the optional release callback. | 26 | 1 | 2 |

The queue address for running thread ID 6 is 0x80038950, one past the three entries declared in variables.h. Both images pass this address. Tests observe the value without dereferencing it. They establish neither valid queue storage there nor actual PI hardware behavior. The original thread range and fallback are unchanged.

## Verification

- Run `python3 -B scripts/verify-init-callers.py` with Unicorn and the WSL toolchain. The suite checks 142 raw IDO words and 12 relocations. Per image it covers 42 PI request sequences, 16 dispatch cases and eight record updates. SDK and audio callees are fixtures. The release fixture changes flags and clobbers v1 to exercise the saved pointer and reload.
- The shared compiler check also passed `python3 -B scripts/verify-transform-callers.py` with 230 words, 28 relocations and 383 guest cases per image. The original 541-slot inventory passed.
- A separate native fixture passed 65,586 cases at each of GCC -O0, -O2 and -O3 with undefined-behavior traps, including every 16-bit ID.
- Private padding and assembly reproduced all three production objects. Focused Make preserved all 1,475 object hashes, map, ELF, extracted image and progress CSV. Existing unrelated pointer/integer and Make recipe warnings remain. The ELF recount confirmed 5,919/5,919 converted slots exact.
- Independent US ROM reproduction passed for 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
