# Three event dispatchers match directly - 2026-12-24

[Note 3992](3992-game-dual-event-guards-20261224.md) left six schedule corrections on each of the selector 10 callbacks. Checking the receiver definitions resolved the remaining difference. The first argument of `func_15147D64`, `func_15191B8C` and `func_151494E0` is an s32 address, followed by a u8 selector. Expressing both calls as conversions of the same record address lets IDO save and reload it without a volatile pointer local. This conversion assumes the N64 32-bit address space.

| Callback | Selector | Event target and code | Direct words | Guards removed |
| --- | --- | --- | ---: | ---: |
| func_151AA17C | 10 | Pointer at owner+0x18 and byte at +0x1C | 21 | 6 |
| func_151AA210 | 10 | Pointer at owner+0x18 and byte at +0x1C | 21 | 6 |
| func_1507FF94 | 13 | Owner itself and byte at +0x3B | 17 | 5 |

## Verification

Run `python3 -B scripts/verify-dual-event-dispatch.py` in the US build environment with Unicorn. The verifier checks both callback registrations and the two direct calls to func_1507FF94. It binds eight JAL relocations and compares all 59 words against the retail image with no word patches.

- The guest tests ran 80 cases per function. They check selector, target, shared stack address, padding, register clobbers and propagation of edits by the first receiver. The selector 10 pair also forwards the original owner. The receivers are stubbed.
- Each of -O0, -O2 and -O3 passed 768 native 32-bit UBSan cases covering every code byte for each callback.
- Private compilation preserved symbols and relocations in both units. The complete padded objects covering 41 and 16 functions were unchanged. Make rebuilt each owner separately. Both passes preserved all 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes.
- Both rebuilt 67,108,864-byte US ROMs passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The 541 original slots still include 136 retained assembly slots. All 5,915 linked C functions match. There are now 97,735 word guards across 1,793 functions and 4,122 guard-free functions.
