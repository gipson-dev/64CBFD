# Six effect callbacks match directly in C - 2026-12-24

The six callbacks in `generated_1C2C60.c` now emit all 172 instructions directly. The 26 removed guards covered register allocation.

| Functions | Words each | Guards removed per function | Recovery |
| --- | ---: | ---: | --- |
| `func_15196330`, `func_151963B4` | 33 | 9 | Use signed selector bytes directly. Preserve the record pointer across the first callback and read the second selector afterward. |
| `func_151993E4`, `func_1519BEB8` | 26 | 2 | Promote the unsigned object ID to a full integer and clear the first matching slot's flag. |
| `func_1519944C`, `func_1519BF20` | 27 | 2 | Use the same six-entry search to set the flag. |

In `generated_174BF0.c`, `func_151479E0` and `func_15147A30` dispatch through D_8008A2F0 and D_8008A340. Both retail callers preserve the owner in A0 and ignore V0. Their C now passes the owner explicitly. The slot-three handlers have void returns. Both 20-word dispatchers were already exact and receive no extra credit.

## Verification

- Run `python3 -B scripts/verify-effect-id-callbacks.py` with Unicorn installed. All 212 instructions match retail after relocation and match the linked ELF. The six table registrations are checked against the reference image.
- 3,072 big-endian MIPS cases cover all byte IDs, duplicates, misses, disabled selectors and changed records. The first callback can replace the owner pointer's target and change the original record's second selector. The flag callback then resolves the replacement object's ID. This uses modeled first and final helpers.
- The 32-bit native harness ran the same cases at -O0, -O2 and -O3 with UBSan traps. Its standalone entry realigns the stack. It rejected a five-entry search and reading the selector from the replacement record. No gameplay claim is made.
- Reversing only the 26 expected instruction changes reproduced the previous compact text hash. Six function hashes and the full text hash were updated in the literal-pool manifest. The owner check preserved all 69 extents, 471 relocation locations and literal bindings. Both private padded objects matched production.
- Make recompiled both owners. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,538 word guards across 1,762 functions and 4,153 guard-free functions (70.21% of 5,915).
