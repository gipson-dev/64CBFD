# Attachment and owner handlers match directly in C - 2026-12-24

Two more callbacks now save the original event value in the first comparison. The attachment callback uses a typed word pair for command 0x2D. Its release command still uses the short event layout. Each handler has a 24-byte frame and one release-helper relocation.

| Function | Dispatcher | Slot | Release commands | Instructions | Guards removed |
| --- | --- | --- | --- | --- | --- |
| func_150D596C | func_15149434 | 40 | 0, 3, 0x2F | 48 | 4 |
| func_150C5D0C | func_150C5CC4 | 1 | 0 | 43 | 5 |

## Verification

Run `python3 -B scripts/verify-identity-swaps.py` against the current sources.

- All 91 relocated instructions and the two alignment words after func_150C5D0C match the ELF and retail image.
- The nineteen-handler suite passed 19,532 MIPS dispatcher cases and 58,368 native cases. Native builds used three 32-bit UBSan profiles with strict aliasing disabled. The harness checks release targets and arguments with simulated returns. No gameplay session was run.
- Each handler now has four overlap cases. The payload identity bytes occupy the destination word, so the expected identity comes from the word after the replacement store. In two layouts the payload also covers the selector. The fixture keeps the high byte equal to the correct slot so those tests still reach the target callback.
- The separate func_1519E818 probe remains guarded. Removing its release temporaries also changed scheduling around the global clear.
- Both private padded objects matched production. Make rebuilt both units and the companion 1028F0 object. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,335 word guards across 1,719 functions and 4,196 guard-free functions (70.94% of 5,915).
