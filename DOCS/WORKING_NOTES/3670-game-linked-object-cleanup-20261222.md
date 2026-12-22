# Linked object cleanup - 2026-12-22

## Two related record layouts

Both 32-word functions read one link at a time and skip null entries. Each callback can change the next link. The separate tests preserve that ordering. Neither function clears its own fields.

| Routine | Object offsets | Audio handle offsets | Direct wrappers |
| --- | --- | --- | --- |
| func_150FDC2C | 0x134, 0x138 | 0x164, 0x166 | func_150FDCAC, func_150FDCD8 |
| func_151BE138 | 0x30, 0x34, 0x38, 0x3C | None | func_151BE1B8, func_151BE1E4 |

The wrappers pass the original owner to the cleanup helper, then forward that owner to their respective continuation. The extracted image scan found these four direct calls and no absolute pointers to the two helpers. Object calls use func_1516972C with struct102 pointers. Audio calls use func_100111C8 with unsigned halfwords. The owner views begin at offsets 0x110 and 0x28. IDO preserves the initial double read and the subsequent pointer lifetime across calls.

## Verification against 1b077e43

Each helper emits directly with four call relocations and no word guards. The two full objects match byte for byte. MIPS tests exercised both wrappers per helper with 16 presence masks and nine callback behaviors, for 576 executions. The controlled calls checked exact argument order, high-bit audio handles, changes to later links and owner forwarding. The two native optimization levels passed 576 calls and rejected 16 mutations. The earlier bone, effect, dispatcher and actor regressions passed.

Make preserved all 1,475 object hashes, map, ELF, guard CSV and 189,088 protected bytes. Only the two language tags changed in aggregate and Game progress. The linked recount reached 5,594/5,594 with zero drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host build or gameplay claim.
