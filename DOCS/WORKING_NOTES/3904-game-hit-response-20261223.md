# Actor hit response

`func_1505B9C4` applies a hit to the target, updates health and motion, sends two participant notifications, and selects the reaction. The local HitResponse layout follows the 40-byte indexing in retail. The older 24-byte struct252 remains intact for its other uses. The 32-bit address conversions here reflect the N64 ABI.

## Callers and argument widths

| Caller | JAL | Evidence |
| --- | --- | --- |
| func_1505C1E4 | 0x1505C7B0 | Separate table arguments. The delay slot writes the damage mask. The caller overwrites v0 with the updated bitmask. |
| func_1505D024 | 0x1505D1A0 | The delay slot copies the same table pointer into a2. The caller returns its saved bitmask. |

Neither caller consumes a return value. No aligned literal function pointer was found in the decompressed image. The routine now returns void.

The call at 0x1505C034 passes the decremented slot as a full word. The earlier u8 prototype from [Note 3903](3903-game-reaction-sequence-20261223.md) introduced an extra mask. Declaring func_1505E874 with an s32 slot preserves the observed call. The receiver saves that argument without reading it. Both source files with calls were rebuilt and their full padded objects matched their baselines.

## Dispatch and verification

The override key is used only when its high bit is set. The callback may change the selected key. Key 0x27 bypasses callback dispatch and suppresses the reaction. A nonzero base sound takes priority. The 37 consecutive callback pointers at D_80086694 before the zero entry resolve to 37 distinct converted functions.

- IDO emitted 479 words with the retail 104-byte frame and 54 relocations. Of 54 guards, 25 restore local stack offsets, 27 restore scheduling, and two bind the D_800CC5EC alias of D_800CC2D0 plus 0x31C. The project total is 94,550. Both the stale word and stale input relocation trials were rejected.
- Retail, raw IDO, and padded big-endian MIPS agreed across 1,600 prepared cases entered at both JAL sites. Tests checked actor and state memory, restored player context, callback selection, helper arguments and call order. Retail issued 977 callback calls, 3,200 participant notifications and 489 reaction starts.
- Native 32-bit GCC at -O0 and -O2 matched the retail traces. Both detected changes to the lift threshold, stun protection, key bypass and immunity mask. Helper and callback internals were intercepted. Live gameplay remains untested.
- Both production compiles preserved all 1,475 objects, the ELF, map, decompressed image and all 189,088 protected data bytes. Only the hit response changed language. All 5,850 converted functions match. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- The inventory of 541 original slots leaves 201 assembly routines totaling 161,940 bytes and 65 frames for review.
