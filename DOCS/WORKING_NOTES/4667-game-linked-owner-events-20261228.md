# Game linked owner events - 2026-12-28

| Event callback | Table slot | Release command | Guards before | Guards now |
| --- | ---: | ---: | ---: | ---: |
| [dispatchLinkedOwnerEvent](../../conker/src/game/generated_12D630.c#L42) (func_15100230) | 59 | 0x48 | 28 | 6 |
| [dispatchEffectRayOwnerEvent](../../conker/src/game/generated_124260.c#L204) (func_150F7310) | 55 | 0x3E | 12 | 6 |

Both use the callback signature of D_8008A8D8 and the normal IDO -O2 -g3 build. Removed the special -O1 build from [Note 676](676-game-owner-event-callback-match-20261002.md). Each 35-word callback has a 32-byte frame, two direct helper bindings and 29 words matching before guards. A pointer match skips the byte comparison. An ID match alone also releases the object. Other events forward the packet, command, target, ID address and object without reading the packet.

The six guards at words 12 through 17 move the stack reload of the incoming owner ahead of the first comparison and adjust its branch displacement. The ID dereference stays conditional. A private exact variant read a volatile parameter through an unqualified lvalue. It was rejected because that access is undefined in C.

## Verification

- [The regression](../../scripts/verify-linked-owner-events.py) compares raw IDO output, expected replacements, both helper bindings, the linked US slots, the 74-entry table and its 92-byte dispatcher at 0x15149434. Each handler passed 1,024 cases through the dispatcher on each of raw and retail MIPS. The pointer-only match put the ID on an unmapped page. Forwarded events used an unmapped packet.
- Each callback passed 1,024 native SDK32 cases at each of -O0, -O2 and -O3 with UBSan traps. Three negative controls per profile changed the release command, comparison logic and forwarded ID address. Release and forwarding helpers were modeled. No runtime visual or hardware check was performed.
- 1,474 of 1,475 objects stayed identical. The only change in generated_12D630.c.o and the entire linked ELF was the low byte of func_15100230's symbol size, from 136 to 140. IDO now emits the final delay-slot NOP previously provided by padding. All instructions, addresses, map, binary and progress CSV stayed identical. Production matched the independent predicted ELF exactly. Existing duplicate Make recipe warnings remain.
- All 5,919 linked functions match without drift and the assembly audit retained 132 entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private trials for func_150D01A0 and func_1503B840 did not change production.
